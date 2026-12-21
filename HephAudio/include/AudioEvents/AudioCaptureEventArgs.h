#ifndef HEPHAUDIO_AUDIOEVENTS_AUDIOCAPTUREEVENTARGS_H
#define HEPHAUDIO_AUDIOEVENTS_AUDIOCAPTUREEVENTARGS_H
#include "HephAudioShared.h"
#include "AudioEventArgs.h"
#include "AudioBuffer.h"

/** @file */

namespace HephAudio {
/**
 * @brief Struct for storing the arguments for the audio capture events.
 *
 */
struct HEPH_API AudioCaptureEventArgs : public AudioEventArgs {
	/**
	 * Captured audio data.
	 *
	 */
	AudioBuffer captureBuffer;

	/**
	 * @copydoc constructor
	 *
	 * @param pNativeAudio @copydetails AudioEventArgs::pNativeAudio
	 * @param captureBuffer @copydetails captureBuffer
	 */
	AudioCaptureEventArgs(Native::NativeAudio* pNativeAudio, AudioBuffer& captureBuffer);
};
}

#endif
