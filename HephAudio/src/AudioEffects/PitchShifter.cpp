#include "AudioEffects/PitchShifter.h"
#include "Fourier.h"
#include "HephMath.h"

using namespace Heph;

namespace HephAudio {
PitchShifter::PitchShifter() : OlaEffect(), pitchFactor(1) {}

PitchShifter::PitchShifter(size_t hopSize, const Window& wnd) : PitchShifter(0, hopSize, wnd) {}

PitchShifter::PitchShifter(double toneChange, size_t hopSize, const Window& wnd)
		: OlaEffect(hopSize, wnd) {
	this->SetToneChange(toneChange);
}

std::string PitchShifter::Name() const {
	return "Pitch Shifter";
}

size_t PitchShifter::CalculateRequiredFrameCount(
		size_t outputFrameCount, const AudioFormatInfo& formatInfo) const {
	return outputFrameCount +
			(size_t)ceil(this->GetWindowSize() * HEPH_MATH_MAX(this->pitchFactor, 1.0));
}

double PitchShifter::GetToneChange() const {
	return 12 * log2(this->pitchFactor);
}

void PitchShifter::SetToneChange(double toneChange) {
	this->pitchFactor = pow(2, toneChange / 12);
}

void PitchShifter::ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
		size_t startIndex, size_t frameCount) {
	const AudioFormatInfo& formatInfo = inputBuffer.FormatInfo();
	const int64_t currentIndex = this->currentIndex;
	const int64_t firstFrameIndex = currentIndex + startIndex;
	const int64_t endIndex = firstFrameIndex + frameCount;
	const int64_t wndSize = this->wnd.Size();
	const int64_t ioFrameCount = outputBuffer.FrameCount() + currentIndex;
	const double overflowFactor = 1.0 / this->CalculateMaxNumberOfOverlaps();

	for (int64_t i = this->CalculateFirstWindowStartIndex(startIndex) + currentIndex; i < endIndex;
			i += this->hopSize) {
		const int64_t kStart = HEPH_MATH_MAX(firstFrameIndex - i, (int64_t)0);
		const int64_t kEnd = HEPH_MATH_MIN(HEPH_MATH_MIN(wndSize, endIndex - i),
				(int64_t)ceil((ioFrameCount - i) / this->pitchFactor));
		for (size_t j = 0; j < formatInfo.channelLayout.count; ++j) {
			for (int64_t k = kStart; k < kEnd; ++k) {
				const int64_t l = i + k - currentIndex;
				const double m = i + k * this->pitchFactor;
				if (m < currentIndex) {
					const size_t n = currentIndex - floor(m);
					if (n <= this->pastSamples.FrameCount()) {
						outputBuffer[l][j] +=
								this->pastSamples[this->pastSamples.FrameCount() - n][j] *
								overflowFactor * this->wnd[k];
					}
				} else {
					outputBuffer[l][j] +=
							inputBuffer[m - currentIndex][j] * overflowFactor * this->wnd[k];
				}
			}
		}
	}
}
}
