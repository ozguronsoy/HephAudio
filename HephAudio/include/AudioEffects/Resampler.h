#ifndef HEPHAUDIO_AUDIOEFFECTS_RESAMPLER_H
#define HEPHAUDIO_AUDIOEFFECTS_RESAMPLER_H
#include "HephAudioShared.h"
#include "DoubleBufferedAudioEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief changes the sample rate.
 *
 */
class HEPH_API Resampler : public DoubleBufferedAudioEffect {
protected:
	/**
	 * the sample rate the input will be converted to.
	 *
	 */
	size_t outputSampleRate;

public:
	/** @copydoc default_constructor */
	Resampler();

	/**
	 * @copydoc constructor
	 *
	 * @param outputSampleRate @copydetails outputSampleRate
	 *
	 */
	explicit Resampler(size_t outputSampleRate);

	/** @copydoc destructor */
	virtual ~Resampler() = default;

	virtual std::string Name() const override;
	virtual size_t CalculateRequiredFrameCount(
			size_t outputFrameCount, const AudioFormatInfo& formatInfo) const override;
	virtual size_t CalculateOutputFrameCount(
			size_t inputFrameCount, const AudioFormatInfo& formatInfo) const override;
	virtual size_t CalculateAdvanceSize(
			size_t renderFrameCount, const AudioFormatInfo& formatInfo) const override;

	/**
	 * gets the output sample rate.
	 *
	 */
	virtual size_t GetOutputSampleRate() const;

	/**
	 * sets the output sample rate.
	 *
	 * @param outputSampleRate @copydetails outputSampleRate
	 *
	 */
	virtual void SetOutputSampleRate(size_t outputSampleRate);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;
	virtual AudioBuffer CreateOutputBuffer(
			const AudioBuffer& inputBuffer, size_t startIndex, size_t frameCount) const override;
	virtual void InitializeOutputBuffer(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) const override;
};
}

#endif
