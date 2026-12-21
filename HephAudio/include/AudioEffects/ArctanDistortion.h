#ifndef HEPHAUDIO_AUDIOEFFECTS_ARCTANDISTORTION_H
#define HEPHAUDIO_AUDIOEFFECTS_ARCTANDISTORTION_H
#include "HephAudioShared.h"
#include "AudioEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief Applies soft-clipping distortion via arctan function.
 *
 */
class HEPH_API ArctanDistortion : public AudioEffect {
protected:
	/**
	 * Controls the amount of distortion.
	 * Must be non-negative.
	 *
	 */
	double factor;

public:
	/** @copydoc default_constructor */
	ArctanDistortion();

	/**
	 * @copydoc constructor
	 *
	 * @param factor @copydetails factor
	 *
	 */
	explicit ArctanDistortion(double factor);

	/** @copydoc destructor */
	virtual ~ArctanDistortion() = default;

	virtual std::string Name() const override;

	/**
	 * Gets the factor.
	 *
	 */
	virtual double GetFactor() const;

	/**
	 * Sets the facotr.
	 *
	 * @param factor @copydetails factor
	 */
	virtual void SetFactor(double factor);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;
};
}

#endif
