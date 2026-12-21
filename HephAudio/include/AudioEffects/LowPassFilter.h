#ifndef HEPHAUDIO_AUDIOEFFECTS_LOWPASSFILTER_H
#define HEPHAUDIO_AUDIOEFFECTS_LOWPASSFILTER_H
#include "HephAudioShared.h"
#include "Equalizer.h"

/** @file */

namespace HephAudio {
/**
 * @brief Removes the frequencies that are greater than the cutoff frequency.
 *
 */
class HEPH_API LowPassFilter : public Equalizer {
protected:
	using Equalizer::FrequencyRange;
	using Equalizer::GetFrequencyRanges;
	using Equalizer::AddFrequencyRange;
	using Equalizer::ModifyFrequencyRange;
	using Equalizer::RemoveFrequencyRange;

public:
	/** @copydoc default_constructor */
	LowPassFilter();

	/**
	 * @copydoc constructor
	 *
	 * @param f Cutoff frequency.
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	LowPassFilter(double f, size_t hopSize, const Window& wnd);

	/** @copydoc destructor */
	virtual ~LowPassFilter() = default;

	virtual std::string Name() const override;

	/**
	 * Gets the cutoff frequency.
	 *
	 */
	virtual double GetCutoffFreq() const;

	/**
	 * Sets the cutoff frequency.
	 *
	 * @param f Cutoff frequency.
	 *
	 */
	virtual void SetCutoffFreq(double f);
};
}

#endif
