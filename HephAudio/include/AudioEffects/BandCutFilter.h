#ifndef HEPHAUDIO_AUDIOEFFECTS_BANDCUTFILTER_H
#define HEPHAUDIO_AUDIOEFFECTS_BANDCUTFILTER_H
#include "HephAudioShared.h"
#include "Equalizer.h"

/** @file */

namespace HephAudio {
/**
 * @brief Removes the frequencies that are in the provided frequency band.
 *
 */
class HEPH_API BandCutFilter : public Equalizer {
protected:
	using Equalizer::FrequencyRange;
	using Equalizer::GetFrequencyRanges;
	using Equalizer::AddFrequencyRange;
	using Equalizer::ModifyFrequencyRange;
	using Equalizer::RemoveFrequencyRange;

public:
	/** @copydoc default_constructor */
	BandCutFilter();

	/**
	 * @copydoc constructor
	 *
	 * @param f1 First frequency.
	 * @param f2 Second frequency.
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	BandCutFilter(double f1, double f2, size_t hopSize, const Window& wnd);

	/** @copydoc destructor */
	virtual ~BandCutFilter() = default;

	virtual std::string Name() const override;

	/**
	 * Gets the first frequency.
	 *
	 */
	virtual double GetF1() const;

	/**
	 * Sets the first frequency.
	 *
	 * @param f First frequency.
	 *
	 */
	virtual void SetF1(double f);

	/**
	 * Gets the second frequency.
	 *
	 */
	virtual double GetF2() const;

	/**
	 * Sets the second frequency.
	 *
	 * @param f Second frequency.
	 *
	 */
	virtual void SetF2(double f);
};
}

#endif
