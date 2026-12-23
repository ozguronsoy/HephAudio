#include "AudioEffects/RmsNormalizer.h"
#include "Exceptions/InvalidArgumentException.h"
#include <algorithm>
#include <cmath>

#define DEFAULT_RMS (0.1 * (HEPH_AUDIO_SAMPLE_MAX))

using namespace Heph;

namespace HephAudio {
RmsNormalizer::RmsNormalizer() : RmsNormalizer(DEFAULT_RMS) {}

RmsNormalizer::RmsNormalizer(heph_audio_sample_t targetRms) : RmsNormalizer(targetRms, 0.99) {}

RmsNormalizer::RmsNormalizer(heph_audio_sample_t targetRms, double smoothingFactor)
		: AudioEffect(), threadsCompleted(0), smoothingFactor(smoothingFactor) {
	this->SetTargetRms(targetRms);
}

std::string RmsNormalizer::Name() const {
	return "RMS Normalizer";
}

void RmsNormalizer::ResetInternalState() {
	this->currentRms.clear();
	this->lastGain.clear();
}

void RmsNormalizer::Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) {
	const size_t channelCount = buffer.FormatInfo().channelLayout.count;
	if (this->lastGain.size() != channelCount) {
		this->currentRms.assign(channelCount, 0);
		this->lastGain.assign(channelCount, 1.0);
	}
	AudioEffect::Process(buffer, startIndex, frameCount);
}

double RmsNormalizer::GetTargetRms() const {
	return this->targetRms;
}

void RmsNormalizer::SetTargetRms(double targetRms) {
	if (targetRms < 0) {
		HEPH_RAISE_AND_THROW_EXCEPTION(
				this, InvalidArgumentException(HEPH_FUNC, "targetRms cannot be negative."));
	}

	this->targetRms = targetRms;
}

double RmsNormalizer::GetSmoothingFactor() const {
	return this->smoothingFactor;
}

void RmsNormalizer::SetSmoothingFactor(double smoothingFactor) {
	if (smoothingFactor < 0 || smoothingFactor >= 1) {
		HEPH_RAISE_AND_THROW_EXCEPTION(this,
				InvalidArgumentException(
						HEPH_FUNC, "smoothingFactor must be in the range of [0, 1)."));
	}

	this->smoothingFactor = smoothingFactor;
}

void RmsNormalizer::ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
		size_t startIndex, size_t frameCount) {
	const size_t endIndex = startIndex + frameCount;
	const size_t channelCount = outputBuffer.FormatInfo().channelLayout.count;
	const double sampleCount = outputBuffer.FrameCount();
	std::vector<double> currentGain = this->lastGain;

	std::vector<double> meanSquared(channelCount, 0);
	for (size_t i = startIndex; i < endIndex; ++i) {
		for (size_t j = 0; j < channelCount; ++j) {
			meanSquared[j] += outputBuffer[i][j] * outputBuffer[i][j] / sampleCount;
		}
	}

	{
		std::unique_lock<std::mutex> lk(this->mutex);
		for (size_t j = 0; j < channelCount; ++j) {
			this->currentRms[j] += meanSquared[j];
		}
		this->threadsCompleted++;
		if (this->threadsCompleted == this->threadCount) {
			for (double& rms : this->currentRms) {
				rms = sqrt(rms);
			}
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
		if (this->currentRms[j] == 0) {
			continue;
		}

		const double targetGain = this->targetRms / this->currentRms[j];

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

	std::lock_guard<std::mutex> lk(this->mutex);
	this->threadsCompleted++;
	if (this->threadsCompleted == this->threadCount) {
		this->threadsCompleted = 0;
		std::fill(this->currentRms.begin(), this->currentRms.end(), 0);
	}
}
}
