#ifndef HEPHAUDIO_AUDIOEFFECTS_VIBRATO_H
#define HEPHAUDIO_AUDIOEFFECTS_VIBRATO_H
#include "HephAudioShared.h"
#include "ModulationEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief Changes the pitch of the audio data periodically and mixes the result with the input
 * signal.
 *
 * @note This is a non-causal effect.
 */
class HEPH_API Vibrato : public ModulationEffect {
public:
	using ModulationEffect::Process;

protected:
	/**
	 * Maximum pitch change in terms of semitones.
	 */
	double extent;

	/**
	 * Past samples required for real-time processing.
	 */
	AudioBuffer pastSamples;

public:
	/** @copydoc default_constructor */
	Vibrato();

	/**
	 * @copydoc ModulationEffect(double, const Oscillator&)
	 *
	 * @param extent @copydetails extent
	 */
	Vibrato(double depth, double extent, const Oscillator& lfo);

	/** @copydoc destructor */
	virtual ~Vibrato() = default;

	virtual std::string Name() const override;
	virtual size_t CalculateRequiredFrameCount(
			size_t outputFrameCount, const AudioFormatInfo& formatInfo) const override;
	virtual void ResetInternalState() override;
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;

	/**
	 * Gets the @copydetails extent.
	 *
	 */
	virtual double GetExtent() const;

	/**
	 * Sets extent.
	 *
	 * @param extent @copydetails extent
	 *
	 */
	virtual void SetExtent(double extent);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;

	/**
	 * Calculates the number of past samples required.
	 *
	 * @param inputBuffer Contains the dry data.
	 *
	 */
	virtual size_t CalculatePastSamplesSize(const AudioBuffer& inputBuffer) const;
};
}

#endif
