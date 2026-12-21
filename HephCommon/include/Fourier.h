#ifndef HEPHCOMMON_FOURIER_H
#define HEPHCOMMON_FOURIER_H
#include "HephShared.h"
#include "Complex.h"
#include "Buffers/ComplexBuffer.h"
#include "Buffers/DoubleBuffer.h"

/** @file */

namespace Heph {
/**
 * @brief Class for calculating FFT and Convolution.
 * @note This class cannot be instantiated.
 */
class HEPH_API Fourier final {
private:
	static constexpr bool DIRECTION_FORWARD = true;
	static constexpr bool DIRECTION_BACKWARD = false;

public:
	Fourier() = delete;
	Fourier(const Fourier&) = delete;
	Fourier& operator=(const Fourier&) = delete;

public:
	/**
	 * Computes the forward Fast Fourier Transform.
	 *
	 * @param doubleBuffer Real data in time domain.
	 * @return Complex data in frequency domain.
	 */
	static ComplexBuffer FFT(const DoubleBuffer& doubleBuffer);

	/**
	 * Computes the forward Fast Fourier Transform.
	 *
	 * @param doubleBuffer Real data in time domain.
	 * @param fftSize Size of the FFT. Must be a power of 2, if not the closest power of 2 will be
	 * used.
	 * @return Complex data in frequency domain.
	 */
	static ComplexBuffer FFT(const DoubleBuffer& doubleBuffer, size_t fftSize);

	/**
	 * Computes the forward Fast Fourier Transform.
	 *
	 * @param complexBuffer Contains the time domain data in input, and frequency domain data in
	 * output.
	 */
	static void FFT(ComplexBuffer& complexBuffer);

	/**
	 * Computes the forward Fast Fourier Transform.
	 *
	 * @param complexBuffer Contains the time domain data in input, and frequency domain data in
	 * output.
	 * @param fftSize Size of the FFT. Must be a power of 2, if not the closest power of 2 will be
	 * used.
	 */
	static void FFT(ComplexBuffer& complexBuffer, size_t fftSize);

	/**
	 * Computes the inverse Fast Fourier Transform.
	 *
	 * @param doubleBuffer Real data in time domain.
	 * @param complexBuffer Complex data in frequency domain.
	 */
	static void IFFT(DoubleBuffer& doubleBuffer, ComplexBuffer& complexBuffer);

	/**
	 * Computes the inverse Fast Fourier Transform.
	 *
	 * @param complexBuffer Contains the frequency domain data in input, and time domain data in
	 * output.
	 * @param scale Indicates whether to divide the output by fftSize.
	 */
	static void IFFT(ComplexBuffer& complexBuffer, bool scale);

	/**
	 * Computes the corresponding bin index to the provided frequency.
	 *
	 * @param sampleRate The sampling rate of the transformed signal.
	 */
	static double BinFrequencyToIndex(size_t sampleRate, size_t fftSize, double frequency);

	/**
	 * Computes the corresponding frequency to the provided bin index.
	 *
	 * @param sampleRate The sampling rate of the transformed signal.
	 */
	static double IndexToBinFrequency(size_t sampleRate, size_t fftSize, size_t index);

	/**
	 * Gets the closest power of 2 that is greater than or equal to the bufferSize.
	 *
	 */
	static size_t CalculateFFTSize(size_t bufferSize);

	/**
	 * Computes convolution in Full mode.
	 *
	 * @return The convolution result.
	 */
	static DoubleBuffer Convolve(const DoubleBuffer& source, const DoubleBuffer& kernel);

	/**
	 * Computes convolution.
	 *
	 * @return The convolution result.
	 */
	static DoubleBuffer Convolve(const DoubleBuffer& source, const DoubleBuffer& kernel,
			ConvolutionMode convolutionMode);

private:
	static void ReverseBits(ComplexBuffer& complexBuffer, size_t fftSize);
	static void FFTInternal(ComplexBuffer& complexBuffer, size_t fftSize, bool direction);
};
}

#endif
