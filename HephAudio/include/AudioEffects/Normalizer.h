#ifndef HEPHAUDIO_AUDIOEFFECTS_NORMALIZER_H
#define HEPHAUDIO_AUDIOEFFECTS_NORMALIZER_H
#include "HephAudioShared.h"
#include "AudioEffect.h"
#include <mutex>
#include <condition_variable>
#include <vector>

/** @file */

namespace HephAudio {
/**
 * @brief Normalizes the audio data at the provided amplitude.
 */
class HEPH_API Normalizer : public AudioEffect {
public:
	using AudioEffect::Process;

protected:
	/**
	 * Maximum amplitude of the output signal.
	 *
	 */
	heph_audio_sample_t peakAmplitude;

	/**
	 * The maximum sample of each channel.
	 *
	 */
	std::vector<heph_audio_sample_t> globalMaxSample;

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
	Normalizer();

	/**
	 * @copydoc constructor
	 *
	 * @param peakAmplitude @copydetails peakAmplitude
	 *
	 */
	explicit Normalizer(heph_audio_sample_t peakAmplitude);

	/**
	 * @copydoc constructor
	 *
	 * @param peakAmplitude @copydetails peakAmplitude
	 * @param smoothingFactor @copydetails smoothingFactor
	 *
	 */
	Normalizer(heph_audio_sample_t peakAmplitude, double smoothingFactor);

	/** @copydoc destructor */
	virtual ~Normalizer() = default;

	virtual std::string Name() const override;
	virtual void ResetInternalState() override;
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;

	/**
	 * Gets the peak amplitude.
	 *
	 */
	virtual heph_audio_sample_t GetPeakAmplitude() const;

	/**
	 * Sets the peak amplitude.
	 *
	 * @param peakAmplitude @copydetails peakAmplitude
	 *
	 */
	virtual void SetPeakAmplitude(heph_audio_sample_t peakAmplitude);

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
