#ifndef HEPHAUDIO_AUDIOEFFECTS_HIGHPASSFILTER_H
#define HEPHAUDIO_AUDIOEFFECTS_HIGHPASSFILTER_H
#include "HephAudioShared.h"
#include "Equalizer.h"

/** @file */

namespace HephAudio {
/**
 * @brief Removes the frequencies that are lower than the cutoff frequency.
 *
 */
class HEPH_API HighPassFilter : public Equalizer {
protected:
	using Equalizer::FrequencyRange;
	using Equalizer::GetFrequencyRanges;
	using Equalizer::AddFrequencyRange;
	using Equalizer::ModifyFrequencyRange;
	using Equalizer::RemoveFrequencyRange;

public:
	/** @copydoc default_constructor */
	HighPassFilter();

	/**
	 * @copydoc constructor
	 *
	 * @param f Cutoff frequency.
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	HighPassFilter(double f, size_t hopSize, const Window& wnd);

	/** @copydoc destructor */
	virtual ~HighPassFilter() = default;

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
