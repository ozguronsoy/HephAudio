#ifndef HEPHAUDIO_AUDIOEVENTS_AUDIORENDEREVENTARGS_H
#define HEPHAUDIO_AUDIOEVENTS_AUDIORENDEREVENTARGS_H
#include "HephAudioShared.h"
#include "AudioEventArgs.h"
#include "AudioBuffer.h"
#include "AudioObject.h"

/** @file */

namespace HephAudio {
/**
 * @brief struct for storing the arguments for the audio render events.
 *
 */
struct HEPH_API AudioRenderEventArgs : public AudioEventArgs {
	/**
	 * pointer to the audio object instance that's being rendered.
	 *
	 */
	AudioObject* pAudioObject;

	/**
	 * number of audio frames to  render.
	 *
	 */
	size_t renderFrameCount;

	/**
	 * @copydoc constructor
	 *
	 * @param pNativeAudio @copydetails AudioEventArgs::pNativeAudio
	 * @param pAudioObject @copydetails pAudioObject
	 * @param renderFrameCount @copydetails renderFrameCount
	 */
	AudioRenderEventArgs(
			Native::NativeAudio* pNativeAudio, AudioObject* pAudioObject, size_t renderFrameCount);
};
}

#endif
