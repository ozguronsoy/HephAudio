#ifndef HEPHAUDIO_FFMPEG_FFMPEGENCODEDAUDIOBUFFER_H
#define HEPHAUDIO_FFMPEG_FFMPEGENCODEDAUDIOBUFFER_H
#include "HephAudioShared.h"
#include "EncodedAudioBuffer.h"
#include "FFmpegAudioShared.h"

/** @file */

namespace HephAudio {
/**
 * @brief Stores the audio data that's encoded via [FFmpeg](https://www.ffmpeg.org/).
 *
 */
class HEPH_API FFmpegEncodedAudioBuffer final : public EncodedAudioBuffer {
private:
	using EncodedAudioBuffer::Resize;

private:
	size_t frameCount;
	size_t extraDataSize;
	void* extraData;
	size_t blockAlign;

public:
	/** @copydoc default_constructor */
	FFmpegEncodedAudioBuffer();

	/**
	 * @copydoc constructor
	 *
	 * @param formatInfo Audio format info of the encoded data.
	 */
	explicit FFmpegEncodedAudioBuffer(const AudioFormatInfo& formatInfo);

	FFmpegEncodedAudioBuffer(const FFmpegEncodedAudioBuffer&) = delete;

	/** @copydoc move_constructor */
	FFmpegEncodedAudioBuffer(FFmpegEncodedAudioBuffer&& rhs) noexcept;

	/** @copydoc destructor */
	~FFmpegEncodedAudioBuffer();

	FFmpegEncodedAudioBuffer& operator=(const FFmpegEncodedAudioBuffer&) = delete;
	FFmpegEncodedAudioBuffer& operator=(FFmpegEncodedAudioBuffer&& rhs) noexcept;

	/**
	 * Gets the packet at the provided index.
	 *
	 * @param index Index of the packet.
	 */
	AVPacket*& operator[](size_t index) const;

	/**
	 * Gets the number of packets.
	 *
	 */
	size_t Size() const;

	void Release() override;

	/**
	 * Gets the frame count.
	 *
	 */
	size_t GetFrameCount() const;

	/**
	 * Gets the block align.
	 *
	 */
	size_t GetBlockAlign() const;

	/**
	 * Sets the block align.
	 *
	 */
	void SetBlockAlign(size_t blockAlign);

	/**
	 * Gets the extra data size.
	 *
	 */
	size_t GetExtraDataSize() const;

	/**
	 * Gets the pointer to extra data.
	 *
	 */
	void* GetExtraData() const;

	/**
	 * Sets the extra data.
	 *
	 */
	void SetExtraData(void* pExtraData, size_t extraDataSize);

	/**
	 * Adds a new packet to the buffer.
	 *
	 * @param frameCount Number of frames the packet contains.
	 */
	void Add(AVPacket* packet, size_t frameCount);

	/**
	 * Gets the pointer to the first packet.
	 *
	 */
	AVPacket** begin() const;

	/**
	 * Gets the pointer to the end of the last packet.
	 *
	 */
	AVPacket** end() const;
};
}

#endif
