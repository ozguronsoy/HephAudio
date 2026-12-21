#ifndef HEPHAUDIO_TEST_TESTFILES_H
#define HEPHAUDIO_TEST_TESTFILES_H
#include <vector>
#include <filesystem>

namespace TestFiles {
inline const std::vector<std::filesystem::path> wavFiles = { "test/TestFiles/sine.wav",
	"../test/TestFiles/sine.wav", "../../test/TestFiles/sine.wav",
	"HephAudio/test/TestFiles/sine.wav" };
}

#endif
