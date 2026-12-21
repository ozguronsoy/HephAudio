#ifndef HEPHAUDIO_AUDIOEFFECTS_BANDPASSFILTER_H
#define HEPHAUDIO_AUDIOEFFECTS_BANDPASSFILTER_H
#include "HephAudioShared.h"
#include "Equalizer.h"

/** @file */

namespace HephAudio {
/**
 * @brief Removes the frequencies that are not in the provided frequency band.
 *
 */
class HEPH_API BandPassFilter : public Equalizer {
protected:
	using Equalizer::FrequencyRange;
	using Equalizer::GetFrequencyRanges;
	using Equalizer::AddFrequencyRange;
	using Equalizer::ModifyFrequencyRange;
	using Equalizer::RemoveFrequencyRange;

public:
	/** @copydoc default_constructor */
	BandPassFilter();

	/**
	 * @copydoc constructor
	 *
	 * @param f1 First frequency.
	 * @param f2 Second frequency.
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	BandPassFilter(double f1, double f2, size_t hopSize, const Window& wnd);

	/** @copydoc destructor */
	virtual ~BandPassFilter() = default;

	virtual std::string Name() const override;

	/**
	 * Gets the first frequency.
	 *
	 */
	virtual double GetF1() const;

	/**
	 * Sets the first frequency.
	 *
	 * @param f1 First frequency.
	 *
	 */
	virtual void SetF1(double f1);

	/**
	 * Gets the second frequency.
	 *
	 */
	virtual double GetF2() const;

	/**
	 * Sets the second frequency.
	 *
	 * @param f2 Second frequency.
	 *
	 */
	virtual void SetF2(double f2);
};
}

#endif
