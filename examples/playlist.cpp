// Plays the given audio files one after another.
#include <Audio.h>
#include <AudioPlaylist.h>
#include <filesystem>
#include <iostream>
#include <vector>

using namespace Heph;
using namespace HephAudio;

int main(int argc, char** argv) {
	std::vector<std::filesystem::path> files(argv + 1, argv + argc);
	if (files.empty()) {
		const std::filesystem::path assetsDir = HEPHAUDIO_ASSETS_DIR;
		files = { assetsDir / "205198__neizvestnost__portal-40-sec.mp3",
			assetsDir / "enjoy-your-stay-at-death-hotel.wav" };
	}

	Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER;

	Audio audio;
	audio.InitializeRender();

	// Streams the files, removing each one from the playlist when it finishes.
	AudioPlaylist playlist(audio, files);
	playlist.Start();

	std::cout << "Playing " << files.size() << " files, press enter to exit." << std::endl;
	std::cin.get();

	return 0;
}
