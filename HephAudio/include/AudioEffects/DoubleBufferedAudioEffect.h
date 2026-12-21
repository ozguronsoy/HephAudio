#ifndef HEPHAUDIO_AUDIOEFFECTS_DOUBLEBUFFEREDAUDIOEFFECT_H
#define HEPHAUDIO_AUDIOEFFECTS_DOUBLEBUFFEREDAUDIOEFFECT_H
#include "HephAudioShared.h"
#include "AudioEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief Base class for audio effects that use a temporary buffer while processing.
 */
class HEPH_API DoubleBufferedAudioEffect : public AudioEffect {
public:
	using AudioEffect::Process;

protected:
	/** @copydoc default_constructor */
	DoubleBufferedAudioEffect();

public:
	/** @copydoc destructor */
	virtual ~DoubleBufferedAudioEffect() = default;

	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;

protected:
	/**
	 * Creates the output buffer but does not initialize it.
	 *
	 * @param inputBuffer Contains the audio data which will be processed.
	 * @param startIndex Index of the first sample to process.
	 * @param frameCount Number of frames to process.
	 *
	 */
	virtual AudioBuffer CreateOutputBuffer(
			const AudioBuffer& inputBuffer, size_t startIndex, size_t frameCount) const;

	/**
	 * Initializes the output buffer.
	 *
	 * @param inputBuffer Contains the audio data which will be processed.
	 * @param outputBuffer Contains the processed audio data.
	 * @param startIndex Index of the first sample to process.
	 * @param frameCount Number of frames to process.
	 *
	 */
	virtual void InitializeOutputBuffer(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) const;
};
}

#endif
