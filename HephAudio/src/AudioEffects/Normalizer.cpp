#include "AudioEffects/Normalizer.h"
#include "Exceptions/InvalidArgumentException.h"
#include "HephMath.h"

using namespace Heph;

namespace HephAudio {
Normalizer::Normalizer() : Normalizer(HEPH_AUDIO_SAMPLE_MAX) {}

Normalizer::Normalizer(heph_audio_sample_t peakAmplitude) : Normalizer(peakAmplitude, 0.99) {}

Normalizer::Normalizer(heph_audio_sample_t peakAmplitude, double smoothingFactor)
		: AudioEffect(), threadsCompleted(0), smoothingFactor(smoothingFactor) {
	this->SetPeakAmplitude(peakAmplitude);
}

std::string Normalizer::Name() const {
	return "Normalizer";
}

void Normalizer::ResetInternalState() {
	this->globalMaxSample.clear();
	this->lastGain.clear();
}

void Normalizer::Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) {
	const size_t channelCount = buffer.FormatInfo().channelLayout.count;
	if (this->lastGain.size() != channelCount) {
		this->globalMaxSample.assign(channelCount, HEPH_AUDIO_SAMPLE_MIN);
		this->lastGain.assign(channelCount, 1.0);
	}
	AudioEffect::Process(buffer, startIndex, frameCount);
}

heph_audio_sample_t Normalizer::GetPeakAmplitude() const {
	return this->peakAmplitude;
}

void Normalizer::SetPeakAmplitude(heph_audio_sample_t peakAmplitude) {
	if (peakAmplitude < 0) {
		HEPH_RAISE_AND_THROW_EXCEPTION(
				this, InvalidArgumentException(HEPH_FUNC, "peakAmplitude cannot be negative."));
	}

	this->peakAmplitude = peakAmplitude;
}

double Normalizer::GetSmoothingFactor() const {
	return this->smoothingFactor;
}

void Normalizer::SetSmoothingFactor(double smoothingFactor) {
	if (smoothingFactor < 0 || smoothingFactor >= 1) {
		HEPH_RAISE_AND_THROW_EXCEPTION(this,
				InvalidArgumentException(
						HEPH_FUNC, "smoothingFactor must be in the range of [0, 1)."));
	}

	this->smoothingFactor = smoothingFactor;
}

void Normalizer::ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
		size_t startIndex, size_t frameCount) {
	const size_t endIndex = startIndex + frameCount;
	const size_t channelCount = outputBuffer.FormatInfo().channelLayout.count;
	std::vector<double> currentGain = this->lastGain;

	std::vector<heph_audio_sample_t> maxSample(channelCount, HEPH_AUDIO_SAMPLE_MIN);
	for (size_t i = startIndex; i < endIndex; ++i) {
		for (size_t j = 0; j < channelCount; ++j) {
			const heph_audio_sample_t absSample = fabs(outputBuffer[i][j]);
			maxSample[j] = HEPH_MATH_MAX(absSample, maxSample[j]);
		}
	}

	{
		std::unique_lock<std::mutex> lk(this->mutex);
		for (size_t j = 0; j < channelCount; ++j) {
			this->globalMaxSample[j] = HEPH_MATH_MAX(maxSample[j], this->globalMaxSample[j]);
		}
		this->threadsCompleted++;
		if (this->threadsCompleted == this->threadCount) {
			this->threadsCompleted = 0;
			lk.unlock();
			this->cv.notify_all();
		} else {
			this->cv.wait(lk, [this] {
				return this->threadsCompleted == 0;
			});
			lk.unlock();
		}
	}

	for (size_t j = 0; j < channelCount; ++j) {
		if (this->globalMaxSample[j] == 0) {
			continue;
		}

		const double targetGain = (double)this->peakAmplitude / (double)this->globalMaxSample[j];

		for (size_t i = 0; i < startIndex; ++i) {
			currentGain[j] = currentGain[j] * this->smoothingFactor +
					targetGain * (1.0 - this->smoothingFactor);
		}

		for (size_t i = startIndex; i < endIndex; ++i) {
			currentGain[j] = currentGain[j] * this->smoothingFactor +
					targetGain * (1.0 - this->smoothingFactor);
			outputBuffer[i][j] *= currentGain[j];
		}

		if (endIndex == outputBuffer.FrameCount()) {
			this->lastGain[j] = currentGain[j];
		}
	}
}
}
