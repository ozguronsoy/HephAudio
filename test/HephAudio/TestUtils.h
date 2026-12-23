#ifndef HEPHAUDIO_TEST_TESTUTILS_H
#define HEPHAUDIO_TEST_TESTUTILS_H
#include "AudioBuffer.h"
#include "Fourier.h"
#include "HephMath.h"
#include "Windows/HannWindow.h"
#include <cmath>

namespace TestUtils {
inline HephAudio::AudioBuffer GenerateSine(double frequency, size_t frameCount, uint32_t sampleRate,
		const HephAudio::AudioChannelLayout& channelLayout, double amplitude = 0.5) {
	HephAudio::AudioBuffer buffer(frameCount, channelLayout, sampleRate);
	for (size_t i = 0; i < frameCount; ++i) {
		const double sample = amplitude * sin(2.0 * HEPH_MATH_PI * frequency * i / sampleRate);
		for (size_t j = 0; j < channelLayout.count; ++j) {
			buffer[i][j] = HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(sample);
		}
	}
	return buffer;
}

inline HephAudio::AudioBuffer GenerateConstant(double value, size_t frameCount, uint32_t sampleRate,
		const HephAudio::AudioChannelLayout& channelLayout) {
	HephAudio::AudioBuffer buffer(frameCount, channelLayout, sampleRate);
	for (size_t i = 0; i < frameCount; ++i) {
		for (size_t j = 0; j < channelLayout.count; ++j) {
			buffer[i][j] = HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(value);
		}
	}
	return buffer;
}

inline double Rms(const HephAudio::AudioBuffer& buffer, size_t channel, size_t startIndex,
		size_t frameCount) {
	double sum = 0;
	for (size_t i = startIndex; i < startIndex + frameCount; ++i) {
		const double sample = HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[i][channel]);
		sum += sample * sample;
	}
	return sqrt(sum / frameCount);
}

inline double Peak(const HephAudio::AudioBuffer& buffer, size_t channel, size_t startIndex,
		size_t frameCount) {
	double peak = 0;
	for (size_t i = startIndex; i < startIndex + frameCount; ++i) {
		peak = HEPH_MATH_MAX(peak, fabs(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[i][channel])));
	}
	return peak;
}

inline double DominantFrequency(const HephAudio::AudioBuffer& buffer, size_t channel,
		size_t startIndex, size_t frameCount) {
	const HephAudio::HannWindow wnd(frameCount);
	Heph::DoubleBuffer samples(frameCount);
	for (size_t i = 0; i < frameCount; ++i) {
		samples[i] = HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[startIndex + i][channel]) * wnd[i];
	}

	const Heph::ComplexBuffer spectrum = Heph::Fourier::FFT(samples);
	size_t peakBin = 1;
	for (size_t k = 1; k <= spectrum.Size() / 2; ++k) {
		if (std::abs(spectrum[k]) > std::abs(spectrum[peakBin])) {
			peakBin = k;
		}
	}
	return Heph::Fourier::IndexToBinFrequency(
			buffer.FormatInfo().sampleRate, spectrum.Size(), peakBin);
}
}

#endif
