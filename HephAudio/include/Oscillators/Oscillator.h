#ifndef HEPHAUDIO_OSCILLATORS_OSCILLATOR_H
#define HEPHAUDIO_OSCILLATORS_OSCILLATOR_H
#include "HephAudioShared.h"
#include "Buffers/DoubleBuffer.h"
#include <cmath>
#include <cinttypes>

/** @file */

namespace HephAudio {
/**
 * @brief Base class for oscillators.
 *
 */
class HEPH_API Oscillator {
public:
	/**
	 * Maximum amplitude of the periodic signal.
	 *
	 */
	double peakAmplitude;

	/**
	 * Frequency of the periodic signal.
	 *
	 */
	double frequency;

	/**
	 * Phase angle, in radians, of the periodic signal.
	 *
	 */
	double phase_rad;

	/**
	 * Sampling rate of the periodic signal.
	 *
	 */
	uint32_t sampleRate;

protected:
	/** @copydoc default_constructor */
	Oscillator();

	/**
	 * @copydoc constructor
	 *
	 * @param peakAmplitude @copydetails peakAmplitude
	 * @param frequency @copydetails frequency
	 * @param sampleRate @copydetails sampleRate
	 * @param phase_rad @copydetails phase_rad
	 */
	Oscillator(double peakAmplitude, double frequency, uint32_t sampleRate, double phase_rad);

public:
	/** @copydoc destructor */
	virtual ~Oscillator() = default;

	/**
	 * Calculates the sample at index n.
	 *
	 */
	virtual double operator[](size_t n) const = 0;

	/**
	 * Generates a one-period-long buffer.
	 *
	 */
	Heph::DoubleBuffer GenerateBuffer() const;

	/**
	 * Generates a buffer with the provided size.
	 *
	 * @param size Size of the buffer in samples.
	 */
	Heph::DoubleBuffer GenerateBuffer(size_t size) const;

	/**
	 * Generates a buffer with the provided size.
	 *
	 * @param index Index of the first sample.
	 * @param size Size of the buffer in samples.
	 */
	Heph::DoubleBuffer GenerateBuffer(size_t index, size_t size) const;
};
}

#endif
