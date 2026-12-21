#ifndef HEPHAUDIO_AUDIOEVENTS_AUDIOFINISHEDPLAYINGEVENTRESULT_H
#define HEPHAUDIO_AUDIOEVENTS_AUDIOFINISHEDPLAYINGEVENTRESULT_H
#include "HephAudioShared.h"
#include "EventResult.h"

/** @file */

namespace HephAudio {
/**
 * @brief Contains the result of the finished playing event.
 *
 */
struct HEPH_API AudioFinishedPlayingEventResult : public Heph::EventResult {
	/**
	 * Indicates whether the audio object will be destroyed after the event is handled.
	 *
	 */
	bool destroyAudioObject;

	/** @copydoc default_constructor */
	AudioFinishedPlayingEventResult();
};
}

#endif
