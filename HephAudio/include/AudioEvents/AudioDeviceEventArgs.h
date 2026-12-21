#ifndef HEPHAUDIO_AUDIOEVENTS_AUDIODEVICEEVENTARGS_H
#define HEPHAUDIO_AUDIOEVENTS_AUDIODEVICEEVENTARGS_H
#include "HephAudioShared.h"
#include "AudioEventArgs.h"
#include "AudioDevice.h"

/** @file */

namespace HephAudio {
/**
 * @brief Struct for storing the arguments for the audio device events.
 *
 */
struct HEPH_API AudioDeviceEventArgs : public AudioEventArgs {
	/**
	 * The device that caused the event to be raised.
	 *
	 */
	AudioDevice audioDevice;

	/**
	 * @copydoc constructor
	 *
	 * @param pNativeAudio @copydetails AudioEventArgs::pNativeAudio
	 * @param audioDevice @copydetails audioDevice
	 */
	AudioDeviceEventArgs(Native::NativeAudio* pNativeAudio, AudioDevice audioDevice);
};
}

#endif
