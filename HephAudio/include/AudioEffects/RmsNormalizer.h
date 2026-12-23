#ifndef HEPHAUDIO_AUDIOEFFECTS_RMSNORMALIZER_H
#define HEPHAUDIO_AUDIOEFFECTS_RMSNORMALIZER_H
#include "HephAudioShared.h"
#include "AudioEffect.h"
#include <mutex>
#include <condition_variable>
#include <vector>

/** @file */

namespace HephAudio {
/**
 * @brief Normalizes the audio data at the provided RMS.
 */
class HEPH_API RmsNormalizer : public AudioEffect {
public:
	using AudioEffect::Process;

protected:
	/**
	 * Desired RMS value for the output signal.
	 *
	 */
	double targetRms;

	/**
	 * RMS value of each channel of the current input signal.
	 *
	 */
	std::vector<double> currentRms;

	/**
	 * Last gain of each channel for smooth transition.
	 *
	 */
	std::vector<double> lastGain;

	/**
	 * Factor for smoothing the gain transition.
	 * In the range of [0, 1) where 0 means no smoothing is applied.
	 *
	 */
	double smoothingFactor;

	/**
	 * For editing the globalMaxSample.
	 *
	 */
	std::mutex mutex;

	/**
	 * For waiting all threads to finish updating the globalMaxSample.
	 *
	 */
	std::condition_variable cv;

	/**
	 * Number of threads completed updating the globalMaxSample.
	 *
	 */
	size_t threadsCompleted;

public:
	/** @copydoc default_constructor */
	RmsNormalizer();

	/**
	 * @copydoc constructor
	 *
	 * @param targetRms @copydetails targetRms
	 *
	 */
	explicit RmsNormalizer(heph_audio_sample_t targetRms);

	/**
	 * @copydoc constructor
	 *
	 * @param peakAmplitude @copydetails peakAmplitude
	 * @param smoothingFactor @copydetails smoothingFactor
	 *
	 */
	RmsNormalizer(heph_audio_sample_t peakAmplitude, double smoothingFactor);

	/** @copydoc destructor */
	virtual ~RmsNormalizer() = default;

	virtual std::string Name() const override;
	virtual void ResetInternalState() override;
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;

	/**
	 * Gets the target RMS.
	 *
	 */
	virtual double GetTargetRms() const;

	/**
	 * Sets the target RMS.
	 *
	 * @param targetRms @copydetails targetRms
	 *
	 */
	virtual void SetTargetRms(double targetRms);

	/**
	 * Gets the smoothing factor.
	 *
	 */
	virtual double GetSmoothingFactor() const;

	/**
	 * Sets the smoothing factor.
	 *
	 * @param smoothingFactor @copydetails smoothingFactor
	 *
	 */
	virtual void SetSmoothingFactor(double smoothingFactor);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;
};
}

#endif
