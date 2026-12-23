#include "gtest/gtest.h"
#include "Fourier.h"
#include "HephMath.h"
#include <cmath>

using namespace Heph;
using Complex = std::complex<double>;

static DoubleBuffer GenerateSignal(size_t size) {
	DoubleBuffer signal(size);
	for (size_t i = 0; i < size; ++i) {
		signal[i] = sin(1.3 * i) + 0.5 * cos(0.7 * i + 0.2);
	}
	return signal;
}

static ComplexBuffer DirectDft(const DoubleBuffer& signal, size_t fftSize) {
	ComplexBuffer result(fftSize);
	for (size_t k = 0; k < fftSize; ++k) {
		for (size_t n = 0; n < signal.Size(); ++n) {
			result[k] += signal[n] * std::polar(1.0, -2.0 * HEPH_MATH_PI * k * n / fftSize);
		}
	}
	return result;
}

TEST(FourierTest, FFT) {
	{
		const DoubleBuffer signal = GenerateSignal(64);
		const ComplexBuffer expected = DirectDft(signal, 64);
		const ComplexBuffer result = Fourier::FFT(signal);

		ASSERT_EQ(result.Size(), 64);
		for (size_t k = 0; k < 64; ++k) {
			EXPECT_NEAR(result[k].real(), expected[k].real(), 1e-9);
			EXPECT_NEAR(result[k].imag(), expected[k].imag(), 1e-9);
		}
	}

	{
		const DoubleBuffer signal = GenerateSignal(100);
		const ComplexBuffer expected = DirectDft(signal, 128);
		const ComplexBuffer result = Fourier::FFT(signal);

		ASSERT_EQ(result.Size(), 128);
		for (size_t k = 0; k < 128; ++k) {
			EXPECT_NEAR(result[k].real(), expected[k].real(), 1e-9);
			EXPECT_NEAR(result[k].imag(), expected[k].imag(), 1e-9);
		}
	}

	{
		const DoubleBuffer signal = GenerateSignal(30);
		const ComplexBuffer expected = DirectDft(signal, 64);
		const ComplexBuffer result = Fourier::FFT(signal, 64);

		ASSERT_EQ(result.Size(), 64);
		for (size_t k = 0; k < 64; ++k) {
			EXPECT_NEAR(result[k].real(), expected[k].real(), 1e-9);
			EXPECT_NEAR(result[k].imag(), expected[k].imag(), 1e-9);
		}
	}

	{
		const DoubleBuffer signal = GenerateSignal(100);
		const ComplexBuffer expected = DirectDft(GenerateSignal(64), 64);
		const ComplexBuffer result = Fourier::FFT(signal, 64);

		ASSERT_EQ(result.Size(), 64);
		for (size_t k = 0; k < 64; ++k) {
			EXPECT_NEAR(result[k].real(), expected[k].real(), 1e-9);
			EXPECT_NEAR(result[k].imag(), expected[k].imag(), 1e-9);
		}
	}

	{
		const DoubleBuffer signal = GenerateSignal(50);
		const ComplexBuffer expected = DirectDft(signal, 64);
		ComplexBuffer result(50);
		for (size_t i = 0; i < 50; ++i) {
			result[i] = signal[i];
		}
		Fourier::FFT(result);

		ASSERT_EQ(result.Size(), 64);
		for (size_t k = 0; k < 64; ++k) {
			EXPECT_NEAR(result[k].real(), expected[k].real(), 1e-9);
			EXPECT_NEAR(result[k].imag(), expected[k].imag(), 1e-9);
		}
	}

	{
		DoubleBuffer signal(32);
		for (size_t i = 0; i < 32; ++i) {
			signal[i] = sin(2.0 * HEPH_MATH_PI * 4 * i / 32);
		}
		const ComplexBuffer result = Fourier::FFT(signal);

		EXPECT_NEAR(result[4].imag(), -16.0, 1e-9);
		EXPECT_NEAR(result[28].imag(), 16.0, 1e-9);
		for (size_t k = 0; k < 32; ++k) {
			if (k != 4 && k != 28) {
				EXPECT_NEAR(std::abs(result[k]), 0.0, 1e-9);
			}
		}
	}
}

TEST(FourierTest, IFFT) {
	{
		const DoubleBuffer signal = GenerateSignal(128);
		ComplexBuffer spectrum = Fourier::FFT(signal);
		DoubleBuffer result(128);
		Fourier::IFFT(result, spectrum);

		for (size_t i = 0; i < 128; ++i) {
			EXPECT_NEAR(result[i], signal[i], 1e-12);
		}
	}

	{
		const DoubleBuffer signal = GenerateSignal(64);
		ComplexBuffer spectrum = Fourier::FFT(signal);
		Fourier::IFFT(spectrum, true);

		for (size_t i = 0; i < 64; ++i) {
			EXPECT_NEAR(spectrum[i].real(), signal[i], 1e-12);
			EXPECT_NEAR(spectrum[i].imag(), 0.0, 1e-12);
		}
	}

	{
		const DoubleBuffer signal = GenerateSignal(64);
		ComplexBuffer spectrum = Fourier::FFT(signal);
		Fourier::IFFT(spectrum, false);

		for (size_t i = 0; i < 64; ++i) {
			EXPECT_NEAR(spectrum[i].real(), signal[i] * 64, 1e-10);
		}
	}
}

TEST(FourierTest, BinFrequency) {
	EXPECT_EQ(Fourier::BinFrequencyToIndex(48000, 1024, 0), 0);
	EXPECT_EQ(Fourier::BinFrequencyToIndex(48000, 1024, 1000), 21);
	EXPECT_EQ(Fourier::BinFrequencyToIndex(48000, 1024, 24000), 512);

	EXPECT_EQ(Fourier::IndexToBinFrequency(48000, 1024, 0), 0);
	EXPECT_EQ(Fourier::IndexToBinFrequency(48000, 1024, 21), 984.375);
	EXPECT_EQ(Fourier::IndexToBinFrequency(48000, 1024, 512), 24000);
}

TEST(FourierTest, CalculateFFTSize) {
	EXPECT_EQ(Fourier::CalculateFFTSize(1), 1);
	EXPECT_EQ(Fourier::CalculateFFTSize(2), 2);
	EXPECT_EQ(Fourier::CalculateFFTSize(3), 4);
	EXPECT_EQ(Fourier::CalculateFFTSize(1000), 1024);
	EXPECT_EQ(Fourier::CalculateFFTSize(1024), 1024);
	EXPECT_EQ(Fourier::CalculateFFTSize(1025), 2048);
}

TEST(FourierTest, Convolve) {
	const DoubleBuffer source = GenerateSignal(50);
	const DoubleBuffer kernel = { 0.25, 0.5, 1.0, -0.5, 0.125 };
	DoubleBuffer full(source.Size() + kernel.Size() - 1);
	for (size_t i = 0; i < source.Size(); ++i) {
		for (size_t j = 0; j < kernel.Size(); ++j) {
			full[i + j] += source[i] * kernel[j];
		}
	}

	{
		const DoubleBuffer result = Fourier::Convolve(source, kernel);
		ASSERT_EQ(result.Size(), full.Size());
		for (size_t i = 0; i < full.Size(); ++i) {
			EXPECT_NEAR(result[i], full[i], 1e-12);
		}
	}

	{
		const DoubleBuffer result = Fourier::Convolve(source, kernel, ConvolutionMode::Central);
		ASSERT_EQ(result.Size(), source.Size());
		for (size_t i = 0; i < source.Size(); ++i) {
			EXPECT_NEAR(result[i], full[i + kernel.Size() / 2], 1e-12);
		}
	}

	{
		const DoubleBuffer result =
				Fourier::Convolve(source, kernel, ConvolutionMode::ValidPadding);
		ASSERT_EQ(result.Size(), source.Size() - kernel.Size() + 1);
		for (size_t i = 0; i < result.Size(); ++i) {
			EXPECT_NEAR(result[i], full[i + kernel.Size() - 1], 1e-12);
		}
	}

	EXPECT_TRUE(Fourier::Convolve(kernel, source, ConvolutionMode::ValidPadding).IsEmpty());
	EXPECT_TRUE(Fourier::Convolve(DoubleBuffer(), kernel).IsEmpty());
	EXPECT_TRUE(Fourier::Convolve(source, DoubleBuffer()).IsEmpty());
}
