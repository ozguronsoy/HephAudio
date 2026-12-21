#ifndef HEPHAUDIO_AUDIOEFFECTS_MODULATIONEFFECT_H
#define HEPHAUDIO_AUDIOEFFECTS_MODULATIONEFFECT_H
#include "HephAudioShared.h"
#include "DoubleBufferedAudioEffect.h"
#include "Buffers/DoubleBuffer.h"
#include "Oscillators/Oscillator.h"

/** @file */

namespace HephAudio {
/**
 * @brief Base class for effects that use LFOs.
 */
class HEPH_API ModulationEffect : public DoubleBufferedAudioEffect {
public:
	using DoubleBufferedAudioEffect::Process;

protected:
	/**
	 * Contains one period long data.
	 */
	Heph::DoubleBuffer lfoBuffer;

	/**
	 * Controls the dry/wet mix ratio.
	 * Ranges between 0 and 1.
	 *
	 */
	double depth;

	/**
	 * Index of the last accessed sample.
	 */
	size_t lfoIndex;

protected:
	/** @copydoc default_constructor */
	ModulationEffect();

	/**
	 * @copydoc constructor
	 *
	 * @param depth @copydetails depth
	 * @param lfo Low-frequency oscillator.
	 *
	 */
	ModulationEffect(double depth, const Oscillator& lfo);

public:
	/** @copydoc destructor */
	virtual ~ModulationEffect() = default;

	virtual void ResetInternalState() override;
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;

	/**
	 * Sets the lfo.
	 *
	 * @param lfo Low-frequency oscillator.
	 */
	virtual void SetOscillator(const Oscillator& lfo);

	/**
	 * Gets the depth.
	 *
	 */
	virtual double GetDepth() const;

	/**
	 * Sets the depth.
	 *
	 * @param depth @copydetails depth
	 */
	virtual void SetDepth(double depth);
};
}

#endif
