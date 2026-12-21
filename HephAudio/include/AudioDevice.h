#ifndef HEPHAUDIO_AUDIODEVICE_H
#define HEPHAUDIO_AUDIODEVICE_H
#include "HephAudioShared.h"
#include <string>
#include <cinttypes>

/** @file */

namespace HephAudio {
enum AudioDeviceType {
	Null = 0,

	/**
	 * Indicates the audio device is capable of rendering (playing) audio data.
	 *
	 */
	Render = 1,

	/**
	 * Indicates the device is capable of capturing (recording) audio data.
	 *
	 */
	Capture = 2,

	/**
	 * Indicates the device is capable of both rendering and capturing audio data.
	 *
	 */
	All = Render | Capture
};

inline constexpr AudioDeviceType operator|(const AudioDeviceType& lhs, const AudioDeviceType& rhs) {
	return (AudioDeviceType)((uint8_t)lhs | (uint8_t)rhs);
}

inline constexpr AudioDeviceType& operator|=(AudioDeviceType& lhs, const AudioDeviceType& rhs) {
	lhs = lhs | rhs;
	return lhs;
}

inline constexpr AudioDeviceType operator&(const AudioDeviceType& lhs, const AudioDeviceType& rhs) {
	return (AudioDeviceType)((uint8_t)lhs & (uint8_t)rhs);
}

inline constexpr AudioDeviceType& operator&=(AudioDeviceType& lhs, const AudioDeviceType& rhs) {
	lhs = lhs & rhs;
	return lhs;
}

/**
 * @brief Stores information about an audio device.
 *
 */
struct HEPH_API AudioDevice {
	/**
	 * Unique identifier of the audio device provided by the native API.
	 *
	 */
	std::string id;

	/**
	 * Name of the audio device provided by the native API.
	 *
	 */
	std::string name;

	/**
	 * Audio device type.
	 *
	 */
	AudioDeviceType type;

	/**
	 * Indicates whether the audio device is the system default.
	 *
	 */
	bool isDefault;

	/** @copydoc default_constructor */
	AudioDevice();
};
}

#endif
