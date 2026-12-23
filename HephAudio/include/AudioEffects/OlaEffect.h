#ifndef HEPHAUDIO_AUDIOEFFECTS_OLAEFFECT_H
#define HEPHAUDIO_AUDIOEFFECTS_OLAEFFECT_H
#include "HephAudioShared.h"
#include "DoubleBufferedAudioEffect.h"
#include "Windows/Window.h"
#include "Buffers/DoubleBuffer.h"

/** @file */

namespace HephAudio {
/**
 * @brief Base class for effects that use overlap-add method.
 *
 */
class HEPH_API OlaEffect : public DoubleBufferedAudioEffect {
public:
	using DoubleBufferedAudioEffect::Process;

protected:
	/**
	 * Number of frames to advance each iteration.
	 *
	 */
	size_t hopSize;

	/**
	 * Window that will be applied for overlap-add.
	 *
	 */
	Heph::DoubleBuffer wnd;

	/**
	 * For real-time processing.
	 *
	 */
	size_t currentIndex;

	/**
	 * Past samples for real-time processing.
	 *
	 */
	AudioBuffer pastSamples;

protected:
	/** @copydoc default_constructor */
	OlaEffect();

	/**
	 * @copydoc constructor
	 *
	 * @param hopSize @copydetails hopSize
	 *
	 */
	explicit OlaEffect(size_t hopSize);

	/**
	 * @copydoc constructor
	 *
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	OlaEffect(size_t hopSize, const Window& wnd);

public:
	/** @copydoc destructor */
	virtual ~OlaEffect() = default;

	virtual size_t CalculateRequiredFrameCount(
			size_t outputFrameCount, const AudioFormatInfo& formatInfo) const;
	virtual void ResetInternalState() override;
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;

	/**
	 * Gets the hop size.
	 *
	 */
	virtual size_t GetHopSize() const;

	/**
	 * Sets the hop size.
	 *
	 * @param hopSize @copydetails hopSize
	 *
	 */
	virtual void SetHopSize(size_t hopSize);

	/**
	 * Gets the size of the window.
	 *
	 */
	virtual size_t GetWindowSize() const;

	/**
	 * Sets the window.
	 *
	 * @param wnd @copydetails wnd.
	 *
	 */
	virtual void SetWindow(const Window& wnd);

protected:
	/**
	 * Calculates the maximum number of overlaps.
	 *
	 */
	virtual size_t CalculateMaxNumberOfOverlaps() const;

	/**
	 * Calculates the size of the past samples.
	 *
	 */
	virtual size_t CalculatePastSamplesSize() const;

	/**
	 * Calculates the input buffer index of the first window that overlaps ``startIndex``.
	 *
	 * @param startIndex Index of the first frame to process.
	 *
	 */
	int64_t CalculateFirstWindowStartIndex(size_t startIndex) const;
};
}

#endif
