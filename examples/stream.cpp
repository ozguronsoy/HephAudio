// Plays an audio file without decoding all of it first, useful for long files.
#include <Audio.h>
#include <AudioStream.h>
#include <filesystem>
#include <iostream>

using namespace Heph;
using namespace HephAudio;

int main(int argc, char** argv) {
	const std::filesystem::path filePath = (argc > 1)
			? std::filesystem::path(argv[1])
			: std::filesystem::path(HEPHAUDIO_ASSETS_DIR) / "enjoy-your-stay-at-death-hotel.wav";

	Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER;

	Audio audio;
	audio.InitializeRender();

	// Decodes the file while playing instead of reading the whole file into memory.
	AudioStream stream(audio, filePath);
	stream.Start();

	std::cout << "Streaming " << filePath.filename() << ", press enter to exit." << std::endl;
	std::cin.get();

	return 0;
}
