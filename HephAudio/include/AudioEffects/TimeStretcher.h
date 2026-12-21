#ifndef HEPHAUDIO_AUDIOEFFECTS_TIMESTRETCHER_H
#define HEPHAUDIO_AUDIOEFFECTS_TIMESTRETCHER_H
#include "HephAudioShared.h"
#include "OlaEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief Changes the playback speed of the audio data without changing the pitch.
 *
 */
class HEPH_API TimeStretcher : public OlaEffect {
protected:
	/**
	 * Playback speed factor.
	 *
	 */
	double speed;

public:
	/** @copydoc default_constructor */
	TimeStretcher();

	/**
	 * @copydoc constructor
	 *
	 * @param speed @copydetails speed
	 *
	 */
	explicit TimeStretcher(double speed);

	/**
	 * @copydoc constructor
	 *
	 * @param speed @copydetails speed
	 * @param hopSize @copydetails hopSize
	 *
	 */
	TimeStretcher(double speed, size_t hopSize);

	/**
	 * @copydoc constructor
	 *
	 * @param speed @copydetails speed
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	TimeStretcher(double speed, size_t hopSize, const Window& wnd);

	/** @copydoc destructor */
	virtual ~TimeStretcher() = default;

	virtual std::string Name() const override;
	virtual bool HasRTSupport() const override;
	virtual size_t CalculateRequiredFrameCount(
			size_t outputFrameCount, const AudioFormatInfo& formatInfo) const override;
	virtual size_t CalculateOutputFrameCount(
			size_t inputFrameCount, const AudioFormatInfo& formatInfo) const override;

	/**
	 * Gets the speed factor.
	 *
	 */
	virtual double GetSpeed() const;

	/**
	 * Sets the speed factor.
	 *
	 * @param speed @copydetails speed
	 *
	 */
	virtual void SetSpeed(double speed);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;
};
}

#endif
