// Applies a tremolo effect while playing, without changing the audio data.
#include <Audio.h>
#include <AudioEffects/Tremolo.h>
#include <AudioEvents/AudioRenderEventResult.h>
#include <Oscillators/SineWaveOscillator.h>
#include <filesystem>
#include <iostream>

using namespace Heph;
using namespace HephAudio;

// Called from HephAudio's render thread, after the default handler filled the render buffer.
void ApplyTremolo(const EventParams& params) {
	AudioRenderEventResult* pResult = (AudioRenderEventResult*)params.pResult;
	Tremolo* pTremolo = (Tremolo*)params.userEventArgs["tremolo"];
	pTremolo->Process(pResult->renderBuffer);
}

int main(int argc, char** argv) {
	const std::filesystem::path filePath = (argc > 1)
			? std::filesystem::path(argv[1])
			: std::filesystem::path(HEPHAUDIO_ASSETS_DIR) / "enjoy-your-stay-at-death-hotel.wav";

	Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER;

	Audio audio;
	audio.InitializeRender();

	// Change the volume 8 times per second, the render buffer is in the device's format.
	SineWaveOscillator oscillator(1.0, 8.0, audio.GetRenderFormat().sampleRate, 0.0);
	Tremolo tremolo(1.0, oscillator);

	AudioObject* pObject = audio.Load(filePath);
	pObject->OnRender = HEPHAUDIO_RENDER_HANDLER_MATCH_FORMAT;
	pObject->OnRender += &ApplyTremolo;
	pObject->OnRender.userEventArgs.Add("tremolo", &tremolo); // Must exist while playing.
	pObject->Resume();

	std::cout << "Playing " << filePath.filename() << ", press enter to exit." << std::endl;
	std::cin.get();

	return 0;
}
