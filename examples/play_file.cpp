// Plays an audio file. Pass a file path to play your own file.
#include <Audio.h>
#include <filesystem>
#include <iostream>

using namespace Heph;
using namespace HephAudio;

int main(int argc, char** argv) {
	const std::filesystem::path filePath = (argc > 1)
			? std::filesystem::path(argv[1])
			: std::filesystem::path(HEPHAUDIO_ASSETS_DIR) / "enjoy-your-stay-at-death-hotel.wav";

	// Print errors to the console.
	Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER;

	Audio audio;
	audio.InitializeRender();

	// Load decodes the file without playing it.
	AudioObject* pObject = audio.Load(filePath);
	pObject->OnRender = HEPHAUDIO_RENDER_HANDLER_MATCH_FORMAT; // Convert to the device's format.
	pObject->volume = 0.5;
	pObject->playCount = 2;
	pObject->Resume();

	std::cout << "Playing " << filePath.filename() << ", press enter to exit." << std::endl;
	std::cin.get();

	return 0;
}
