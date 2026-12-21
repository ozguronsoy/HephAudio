#ifndef HEPHAUDIO_AUDIOEFFECTS_OVERDRIVE_H
#define HEPHAUDIO_AUDIOEFFECTS_OVERDRIVE_H
#include "HephAudioShared.h"
#include "AudioEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief Applies overdrive distortion.
 *
 */
class HEPH_API Overdrive : public AudioEffect {
protected:
	/**
	 * Controls the amount of distortion.
	 * In the range of [0, 100].
	 *
	 */
	double drive;

public:
	/** @copydoc default_constructor */
	Overdrive();

	/**
	 * @copydoc constructor
	 *
	 * @param drive @copydetails drive
	 *
	 */
	explicit Overdrive(double drive);

	/** @copydoc destructor */
	virtual ~Overdrive() = default;

	virtual std::string Name() const override;

	/**
	 * Gets the drive.
	 *
	 */
	virtual double GetDrive() const;

	/**
	 * Sets the drive.
	 *
	 * @param drive @copydetails drive
	 */
	virtual void SetDrive(double drive);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;
};
}

#endif
