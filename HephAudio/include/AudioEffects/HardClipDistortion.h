#ifndef HEPHAUDIO_AUDIOEFFECTS_HARDCLIPDISTORTION_H
#define HEPHAUDIO_AUDIOEFFECTS_HARDCLIPDISTORTION_H
#include "HephAudioShared.h"
#include "AudioEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief Applies hard-clipping distortion.
 *
 */
class HEPH_API HardClipDistortion : public AudioEffect {
protected:
	/**
	 * Threshold value.
	 *
	 */
	heph_audio_sample_t clippingLevel;

public:
	/** @copydoc default_constructor */
	HardClipDistortion();

	/**
	 * @copydoc constructor
	 *
	 * @param clippingLevel Threshold value in decibels.
	 *
	 */
	explicit HardClipDistortion(double clippingLevel);

	/** @copydoc destructor */
	virtual ~HardClipDistortion() = default;

	virtual std::string Name() const override;

	/**
	 * Gets the clipping level in decibels.
	 *
	 */
	virtual double GetClippingLevel() const;

	/**
	 * Sets the clipping level.
	 *
	 * @param clippingLevel Threshold value in decibels.
	 */
	virtual void SetClippingLevel(double clippingLevel);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;
};
}

#endif
