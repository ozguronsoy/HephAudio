#include "HephAudioShared.h"

namespace HephAudio {
const char* GetVersion() {
	return HEPHAUDIO_VERSION;
}

unsigned int GetVersionMajor() {
	return HEPHAUDIO_VERSION_MAJOR;
}

unsigned int GetVersionMinor() {
	return HEPHAUDIO_VERSION_MINOR;
}

unsigned int GetVersionPatch() {
	return HEPHAUDIO_VERSION_PATCH;
}
}
