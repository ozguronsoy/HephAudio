// Records 5 seconds from the default input device, then plays it back.
#include <Audio.h>
#include <chrono>
#include <iostream>
#include <thread>

using namespace Heph;
using namespace HephAudio;

// Called from HephAudio's capture thread every time some audio is recorded.
void HandleCapture(const EventParams& params) {
	AudioCaptureEventArgs* pArgs = (AudioCaptureEventArgs*)params.pArgs;
	AudioObject* pRecording = (AudioObject*)params.userEventArgs["recording"];
	pRecording->buffer.Append(pArgs->captureBuffer);
}

int main() {
	Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER;

	Audio audio;
	audio.InitializeRender();
	audio.InitializeCapture(); // Use the default input device.

	// An empty audio object to store the recorded audio.
	const AudioFormatInfo& format = audio.GetCaptureFormat();
	AudioObject* pRecording =
			audio.CreateAudioObject("recording", 0, format.channelLayout, format.sampleRate);

	audio.OnCapture.userEventArgs.Add("recording", pRecording);
	audio.OnCapture = &HandleCapture;

	std::cout << "Recording for 5 seconds..." << std::endl;
	std::this_thread::sleep_for(std::chrono::seconds(5));
	audio.StopCapturing();

	pRecording->OnRender = HEPHAUDIO_RENDER_HANDLER_MATCH_FORMAT;
	pRecording->Resume();

	std::cout << "Playing the recording, press enter to exit." << std::endl;
	std::cin.get();

	return 0;
}
