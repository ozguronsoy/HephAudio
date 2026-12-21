// Slows down an audio file, applies a high-pass filter and normalizes it before playing it.
#include <Audio.h>
#include <AudioEffects/HighPassFilter.h>
#include <AudioEffects/Normalizer.h>
#include <AudioEffects/TimeStretcher.h>
#include <Windows/HannWindow.h>
#include <filesystem>
#include <iostream>

using namespace Heph;
using namespace HephAudio;

int main(int argc, char** argv) {
	const std::filesystem::path filePath = (argc > 1)
			? std::filesystem::path(argv[1])
			: std::filesystem::path(HEPHAUDIO_ASSETS_DIR) /
					"205198__neizvestnost__portal-40-sec.mp3";

	Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER;

	Audio audio;
	audio.InitializeRender();

	AudioObject* pObject = audio.Load(filePath);

	std::cout << "Applying the effects, this may take a while..." << std::endl;

	// Play at 50% speed without changing the pitch.
	TimeStretcher timeStretcher(0.5);
	timeStretcher.Process(pObject->buffer);

	// Remove the frequencies below 300 Hz.
	HighPassFilter hpf(300.0, 1024, HannWindow(4096));
	hpf.SetThreadCount(0); // Use all CPU threads, if the effect supports it.
	hpf.Process(pObject->buffer);

	// Make the loudest sample 90% of the maximum, the filter makes the audio quieter.
	Normalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.9f));
	normalizer.Process(pObject->buffer);

	pObject->OnRender = HEPHAUDIO_RENDER_HANDLER_MATCH_FORMAT;
	pObject->Resume();

	std::cout << "Playing, press enter to exit." << std::endl;
	std::cin.get();

	return 0;
}
