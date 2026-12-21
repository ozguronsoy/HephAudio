#ifndef HEPHAUDIO_AUDIOEVENTS_AUDIORENDEREVENTRESULT_H
#define HEPHAUDIO_AUDIOEVENTS_AUDIORENDEREVENTRESULT_H
#include "HephAudioShared.h"
#include "EventResult.h"
#include "AudioBuffer.h"

/** @file */

namespace HephAudio {
/**
 * @brief Struct for storing the results of the audio render events.
 *
 */
struct HEPH_API AudioRenderEventResult : public Heph::EventResult {
	/**
	 * Contains the audio data that will be rendered.
	 *
	 */
	AudioBuffer renderBuffer;

	/**
	 * Indicates whether this is the last audio data to be rendered.
	 *
	 */
	bool isFinishedPlaying;

	/** @copydoc default_constructor */
	AudioRenderEventResult();
};
}

#endif
