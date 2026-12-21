#ifndef HEPHAUDIO_AUDIOEVENTS_AUDIOFINISHEDPLAYINGEVENTARGS_H
#define HEPHAUDIO_AUDIOEVENTS_AUDIOFINISHEDPLAYINGEVENTARGS_H
#include "HephAudioShared.h"
#include "AudioEventArgs.h"
#include "AudioObject.h"

/** @file */

namespace HephAudio {
/**
 * @brief Struct for storing the arguments for the audio finished playing events.
 *
 */
struct HEPH_API AudioFinishedPlayingEventArgs : public AudioEventArgs {
	/**
	 * Pointer to the audio object instance that's being rendered.
	 *
	 */
	AudioObject* pAudioObject;

	/**
	 * @copydoc constructor
	 *
	 * @param pNativeAudio @copydetails AudioEventArgs::pNativeAudio
	 * @param pAudioObject @copydetails pAudioObject
	 */
	AudioFinishedPlayingEventArgs(Native::NativeAudio* pNativeAudio, AudioObject* pAudioObject);
};
}

#endif
