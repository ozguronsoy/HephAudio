#ifndef HEPHAUDIO_AUDIOEFFECTS_AUDIOEFFECT_H
#define HEPHAUDIO_AUDIOEFFECTS_AUDIOEFFECT_H
#include "HephAudioShared.h"
#include "AudioBuffer.h"
#include <string>

/** @file */

namespace HephAudio {
/**
 * @brief Base class for the audio effects.
 *
 */
class HEPH_API AudioEffect {
protected:
	/**
	 * Number of threads that will be used.
	 */
	size_t threadCount;

protected:
	/** @copydoc default_constructor */
	AudioEffect();

public:
	/** @copydoc destructor */
	virtual ~AudioEffect() = default;

	/**
	 * Gets the name of the audio effect.
	 *
	 */
	virtual std::string Name() const = 0;

	/**
	 * Checks whether the effect can be applied using multiple threads.
	 *
	 */
	virtual bool HasMTSupport() const;

	/**
	 * Checks whether the effect can be applied in real-time.
	 *
	 */
	virtual bool HasRTSupport() const;

	/**
	 * Gets the number of threads that will be used.
	 *
	 */
	virtual size_t GetThreadCount() const;

	/**
	 * Sets the number of threads that will be used.
	 *
	 * @param threadCount @copydetails threadCount
	 */
	virtual void SetThreadCount(size_t threadCount);

	/**
	 * Calculates the number of frames required to obtain the number of frames desired for the
	 * output buffer.
	 *
	 * @param outputFrameCount The number of frames desired for the output buffer.
	 * @param formatInfo The format info of the input buffer.
	 *
	 */
	virtual size_t CalculateRequiredFrameCount(
			size_t outputFrameCount, const AudioFormatInfo& formatInfo) const;

	/**
	 * Calculates the number of frames the buffer will contain after applying the effect.
	 *
	 * @param inputFrameCount The number of frames of the input buffer.
	 * @param formatInfo The format info of the input buffer.
	 *
	 */
	virtual size_t CalculateOutputFrameCount(
			size_t inputFrameCount, const AudioFormatInfo& formatInfo) const;

	/**
	 * Calculates the number of frames to process and advance for the current render event.
	 *
	 * @param renderFrameCount Number of audio frames that will be rendered.
	 * @param formatInfo The format info of the input buffer.
	 *
	 */
	virtual size_t CalculateAdvanceSize(
			size_t renderFrameCount, const AudioFormatInfo& formatInfo) const;

	/**
	 * Resets the variables internally used for processing.
	 *
	 */
	virtual void ResetInternalState();

	/**
	 * Applies the effect.
	 *
	 * @param buffer Contains the audio data which will be processed.
	 *
	 */
	virtual void Process(AudioBuffer& buffer);

	/**
	 * Applies the effect.
	 *
	 * @param buffer Contains the audio data which will be processed.
	 * @param startIndex Index of the first audio frame to process.
	 *
	 */
	virtual void Process(AudioBuffer& buffer, size_t startIndex);

	/**
	 * Applies the effect.
	 *
	 * @param buffer Contains the audio data which will be processed.
	 * @param startIndex Index of the first audio frame to process.
	 * @param frameCount Number of frames to process.
	 *
	 */
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount);

protected:
	/**
	 * Applies the effect using single thread.
	 *
	 * @param inputBuffer Contains the audio data which will be processed.
	 * @param outputBuffer Contains the processed audio data.
	 * @param startIndex Index of the first sample to process.
	 * @param frameCount Number of frames to process.
	 *
	 */
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) = 0;

	/**
	 * Applies the effect using multiple threads.
	 *
	 * @param inputBuffer Contains the audio data which will be processed.
	 * @param outputBuffer Contains the processed audio data.
	 * @param startIndex Index of the first sample to process.
	 * @param frameCount Number of frames to process.
	 *
	 */
	virtual void ProcessMT(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount);
};
}

#endif
