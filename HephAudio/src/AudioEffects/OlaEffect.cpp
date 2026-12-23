#include "AudioEffects/OlaEffect.h"
#include "Windows/HannWindow.h"
#include "Exceptions/InvalidArgumentException.h"
#include "HephMath.h"

using namespace Heph;

namespace HephAudio {
OlaEffect::OlaEffect() : OlaEffect(512) {}

OlaEffect::OlaEffect(size_t hopSize) : OlaEffect(hopSize, HannWindow(hopSize * 4)) {}

OlaEffect::OlaEffect(size_t hopSize, const Window& wnd)
		: DoubleBufferedAudioEffect(), currentIndex(0) {
	this->SetHopSize(hopSize);
	this->SetWindow(wnd);
}

size_t OlaEffect::CalculateRequiredFrameCount(
		size_t outputFrameCount, const AudioFormatInfo& formatInfo) const {
	return outputFrameCount + this->GetWindowSize();
}

void OlaEffect::ResetInternalState() {
	this->currentIndex = 0;
	this->pastSamples.Release();
}

void OlaEffect::Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) {
	const size_t pastSamplesSize = this->CalculatePastSamplesSize();
	const AudioFormatInfo& formatInfo = buffer.FormatInfo();

	if (this->pastSamples.FrameCount() != pastSamplesSize ||
			formatInfo != this->pastSamples.FormatInfo()) {
		this->pastSamples =
				AudioBuffer(pastSamplesSize, formatInfo.channelLayout, formatInfo.sampleRate);
	}

	const AudioBuffer tempBuffer = (frameCount > pastSamplesSize)
			? (buffer.SubBuffer(frameCount - pastSamplesSize, pastSamplesSize))
			: (buffer.SubBuffer(0, frameCount));

	DoubleBufferedAudioEffect::Process(buffer, startIndex, frameCount);

	this->pastSamples <<= tempBuffer.FrameCount();
	this->pastSamples.Replace(tempBuffer, this->pastSamples.FrameCount() - tempBuffer.FrameCount(),
			tempBuffer.FrameCount());

	this->currentIndex += frameCount;
}

size_t OlaEffect::GetHopSize() const {
	return this->hopSize;
}

void OlaEffect::SetHopSize(size_t hopSize) {
	if (hopSize == 0) {
		HEPH_RAISE_AND_THROW_EXCEPTION(
				this, InvalidArgumentException(HEPH_FUNC, "hopSize must be greater than zero."));
	}

	this->hopSize = hopSize;
}

size_t OlaEffect::GetWindowSize() const {
	return this->wnd.Size();
}

void OlaEffect::SetWindow(const Window& wnd) {
	if (wnd.GetSize() == 0) {
		HEPH_RAISE_AND_THROW_EXCEPTION(this,
				InvalidArgumentException(HEPH_FUNC, "window size must be greater than zero."));
	}

	this->wnd = wnd.GenerateBuffer();
}

size_t OlaEffect::CalculateMaxNumberOfOverlaps() const {
	return ceil(((double)this->GetWindowSize()) / ((double)this->hopSize));
}

size_t OlaEffect::CalculatePastSamplesSize() const {
	return this->GetWindowSize();
}

int64_t OlaEffect::CalculateFirstWindowStartIndex(size_t startIndex) const {
	const int64_t hopSize = this->hopSize;
	const int64_t firstFrameIndex = HEPH_MATH_MAX(
			(int64_t)(this->currentIndex + startIndex) - (int64_t)this->GetWindowSize() + 1,
			(int64_t)0);
	return (firstFrameIndex + hopSize - 1) / hopSize * hopSize - (int64_t)this->currentIndex;
}
}
