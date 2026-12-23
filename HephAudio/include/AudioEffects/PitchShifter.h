#ifndef HEPHAUDIO_AUDIOEFFECTS_PITCHSHIFTER_H
#define HEPHAUDIO_AUDIOEFFECTS_PITCHSHIFTER_H
#include "HephAudioShared.h"
#include "OlaEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief Changes the pitch without changing the playback speed.
 *
 */
class HEPH_API PitchShifter : public OlaEffect {
protected:
	/**
	 * Frequency multiplier.
	 *
	 */
	double pitchFactor;

public:
	/** @copydoc default_constructor */
	PitchShifter();

	/** @copydoc FrequencyDomainEffect(size_t, const Window&) */
	PitchShifter(size_t hopSize, const Window& wnd);

	/**
	 * @copydoc constructor
	 *
	 * @param toneChange In semitones. Positive value raises the pitch, negative value lowers it.
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	PitchShifter(double toneChange, size_t hopSize, const Window& wnd);

	/** @copydoc destructor */
	virtual ~PitchShifter() = default;

	virtual std::string Name() const override;
	virtual size_t CalculateRequiredFrameCount(
			size_t outputFrameCount, const AudioFormatInfo& formatInfo) const override;

	/**
	 * Gets the tone change in semitones.
	 *
	 */
	virtual double GetToneChange() const;

	/**
	 * Sets the tone change in semitones.
	 *
	 * @param toneChange In semitones. Positive value raises the pitch, negative value lowers it.
	 *
	 */
	virtual void SetToneChange(double toneChange);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;
};
}

#endif
