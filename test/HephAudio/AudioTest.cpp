#include "gtest/gtest.h"
#include "Audio.h"
#include "TestUtils.h"
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <mutex>
#include <string>
#include <thread>

using namespace Heph;
using namespace HephAudio;

static const AudioFormatInfo FORMAT(
		HEPHAUDIO_FORMAT_TAG_PCM, 16, HEPHAUDIO_CH_LAYOUT_STEREO, 48000);

struct ApiCase {
	AudioAPI api;
	std::string name;
};

class AudioTest : public ::testing::TestWithParam<ApiCase> {};

static const ApiCase APIS[] = {
#if defined(_WIN32)
	{ AudioAPI::WASAPI, "WASAPI" },
	{ AudioAPI::DirectSound, "DirectSound" },
	{ AudioAPI::MMEAPI, "MMEAPI" },
#elif defined(__ANDROID__)
#if __ANDROID_API__ >= HEPHAUDIO_ANDROID_AAUDIO_MIN_API_LEVEL
	{ AudioAPI::AAudio, "AAudio" },
#endif
	{ AudioAPI::OpenSLES, "OpenSLES" },
#elif defined(__APPLE__)
	{ AudioAPI::CoreAudio, "CoreAudio" },
#elif defined(__linux__)
	{ AudioAPI::ALSA, "ALSA" },
#endif
};

INSTANTIATE_TEST_SUITE_P(Apis, AudioTest, ::testing::ValuesIn(APIS),
		[](const ::testing::TestParamInfo<ApiCase>& info) {
			return info.param.name;
		});

struct Recording {
	std::mutex mutex;
	AudioBuffer buffer;
};

static bool FindLoopbackDevices(
		const Audio& audio, AudioDevice& renderDevice, AudioDevice& captureDevice) {
	if (std::getenv("HEPHAUDIO_TEST_DEFAULT_LOOPBACK") != nullptr) {
		renderDevice.id = "default";
		renderDevice.type = AudioDeviceType::Render;
		captureDevice.id = "default";
		captureDevice.type = AudioDeviceType::Capture;
		return true;
	}

	bool renderFound = false;
	bool captureFound = false;
	for (const AudioDevice& device : audio.GetAudioDevices(AudioDeviceType::All)) {
		const bool isAlsaLoopback =
				device.name.find("Loopback") != std::string::npos && device.id.size() >= 2;
		const std::string suffix = isAlsaLoopback ? device.id.substr(device.id.size() - 2) : "";
		const bool isBlackHole = device.name.find("BlackHole") != std::string::npos;
		if (!renderFound && device.type == AudioDeviceType::Render &&
				(suffix == ",0" || isBlackHole ||
						device.name.find("CABLE Input") != std::string::npos)) {
			renderDevice = device;
			renderFound = true;
		} else if (!captureFound && device.type == AudioDeviceType::Capture &&
				(suffix == ",1" || isBlackHole ||
						device.name.find("CABLE Output") != std::string::npos)) {
			captureDevice = device;
			captureFound = true;
		}
	}
	return renderFound && captureFound;
}

TEST_P(AudioTest, Devices) {
	Audio audio(GetParam().api);
	AudioDevice renderDevice, captureDevice;
	if (!FindLoopbackDevices(audio, renderDevice, captureDevice)) {
		GTEST_SKIP() << "No loopback sound card.";
	}

	audio.InitializeRender(&renderDevice, FORMAT);
	EXPECT_EQ(audio.GetRenderDevice().id, renderDevice.id);
	EXPECT_GT(audio.GetRenderFormat().sampleRate, 0);

	audio.InitializeCapture(&captureDevice, FORMAT);
	EXPECT_EQ(audio.GetCaptureDevice().id, captureDevice.id);
	EXPECT_GT(audio.GetCaptureFormat().sampleRate, 0);

	audio.PauseCapture();
	EXPECT_TRUE(audio.IsCapturePaused());
	audio.ResumeCapture();
	EXPECT_FALSE(audio.IsCapturePaused());

	audio.StopCapturing();
	audio.StopRendering();
}

TEST_P(AudioTest, Loopback) {
	Audio audio(GetParam().api);
	AudioDevice renderDevice, captureDevice;
	if (!FindLoopbackDevices(audio, renderDevice, captureDevice)) {
		GTEST_SKIP() << "No loopback sound card.";
	}

	audio.InitializeRender(&renderDevice, FORMAT);
	audio.InitializeCapture(&captureDevice, FORMAT);
	const AudioFormatInfo renderFormat = audio.GetRenderFormat();
	const AudioFormatInfo captureFormat = audio.GetCaptureFormat();

	Recording recording;
	recording.buffer = AudioBuffer(0, captureFormat.channelLayout, captureFormat.sampleRate);
	audio.OnCapture.userEventArgs.Add("recording", &recording);
	audio.OnCapture = [](const EventParams& params) {
		const AudioCaptureEventArgs* pArgs = (const AudioCaptureEventArgs*)params.pArgs;
		Recording* pRecording = (Recording*)params.userEventArgs["recording"];
		std::lock_guard<std::mutex> lock(pRecording->mutex);
		pRecording->buffer.Append(pArgs->captureBuffer);
	};

	AudioObject* pObject = audio.CreateAudioObject(
			"sine", renderFormat.sampleRate, renderFormat.channelLayout, renderFormat.sampleRate);
	pObject->buffer = TestUtils::GenerateSine(1000, renderFormat.sampleRate,
			renderFormat.sampleRate, renderFormat.channelLayout, 0.5);
	pObject->playCount = HEPHAUDIO_INFINITE_LOOP;
	pObject->Resume();

	std::this_thread::sleep_for(std::chrono::seconds(1));
	audio.StopCapturing();
	audio.StopRendering();

	ASSERT_GE(recording.buffer.FrameCount(), 16384);
	const size_t startIndex = recording.buffer.FrameCount() - 8192;
	for (size_t j = 0; j < 2; ++j) {
		EXPECT_NEAR(TestUtils::Rms(recording.buffer, j, startIndex, 8192), 0.5 / sqrt(2), 0.01);
		EXPECT_NEAR(TestUtils::DominantFrequency(recording.buffer, j, startIndex, 8192), 1000, 6);
	}
}

TEST_P(AudioTest, FinishedPlaying) {
	Audio audio(GetParam().api);
	AudioDevice renderDevice, captureDevice;
	if (!FindLoopbackDevices(audio, renderDevice, captureDevice)) {
		GTEST_SKIP() << "No loopback sound card.";
	}

	audio.InitializeRender(&renderDevice, FORMAT);

	const AudioFormatInfo& renderFormat = audio.GetRenderFormat();
	AudioObject* pObject = audio.CreateAudioObject("short", renderFormat.sampleRate / 10,
			renderFormat.channelLayout, renderFormat.sampleRate);
	const Guid id = pObject->id;
	pObject->playCount = 1;
	pObject->Resume();

	const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
	while (audio.AudioObjectExists(id) && std::chrono::steady_clock::now() < deadline) {
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}
	EXPECT_FALSE(audio.AudioObjectExists(id));

	audio.StopRendering();
}
