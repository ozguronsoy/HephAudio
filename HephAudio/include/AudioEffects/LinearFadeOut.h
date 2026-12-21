#ifndef HEPHAUDIO_AUDIOEFFECTS_LINEARFADEOUT_H
#define HEPHAUDIO_AUDIOEFFECTS_LINEARFADEOUT_H
#include "HephAudioShared.h"
#include "AudioEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief applies linear fade-out.
 *
 */
class HEPH_API LinearFadeOut : public AudioEffect {
public:
	using AudioEffect::Process;

protected:
	/**
	 * time, in seconds, of the first audio frame the effect will be applied to.
	 *
	 */
	double startTime;

	/**
	 * duration of the fade-out in seconds.
	 *
	 */
	double duration;

	/**
	 * for real-time processing.
	 *
	 */
	size_t currentIndex;

public:
	/** @copydoc default_constructor */
	LinearFadeOut();

	/**
	 * @copydoc constructor
	 *
	 * @param duration @copydetails duration
	 *
	 */
	explicit LinearFadeOut(double duration);

	/**
	 * @copydoc constructor
	 *
	 * @param duration @copydetails duration
	 * @param startTime @copydetails startTime
	 *
	 */
	LinearFadeOut(double duration, double startTime);

	/** @copydoc destructor */
	virtual ~LinearFadeOut() = default;

	virtual std::string Name() const override;
	virtual void ResetInternalState() override;
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;

	/**
	 * gets the start time in seconds.
	 *
	 */
	virtual double GetStartTime() const;

	/**
	 * sets the start index.
	 *
	 * @param startTime @copydetails startTime
	 */
	virtual void SetStartTime(double startTime);

	/**
	 * gets the duration in seconds.
	 *
	 */
	virtual double GetDuration() const;

	/**
	 * sets the duration.
	 *
	 * @param duration @copydetails duration
	 */
	virtual void SetDuration(double duration);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;
};
}

#endif
