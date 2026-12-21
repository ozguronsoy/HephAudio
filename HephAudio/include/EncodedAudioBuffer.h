#ifndef HEPHAUDIO_ENCODEDAUDIOBUFFER_H
#define HEPHAUDIO_ENCODEDAUDIOBUFFER_H
#include "HephAudioShared.h"
#include "Buffers/BufferBase.h"
#include "AudioFormatInfo.h"

/** @file */

namespace HephAudio {
/**
 * @brief Stores encoded audio data.
 *
 */
class HEPH_API EncodedAudioBuffer : protected Heph::BufferBase<EncodedAudioBuffer, uint8_t> {
	friend class Heph::BufferBase<EncodedAudioBuffer,
			uint8_t>; // BufferBase cannot access its own members from inherited methods for some
					  // reason.

public:
	using Heph::BufferBase<EncodedAudioBuffer, uint8_t>::Size;
	using Heph::BufferBase<EncodedAudioBuffer, uint8_t>::Resize;
	using Heph::BufferBase<EncodedAudioBuffer, uint8_t>::begin;
	using Heph::BufferBase<EncodedAudioBuffer, uint8_t>::end;

protected:
	/**
	 * Format of the encoded audio data.
	 *
	 */
	AudioFormatInfo formatInfo;

public:
	/** @copydoc default_constructor */
	EncodedAudioBuffer();

	/**
	 * @copydoc constructor
	 *
	 * @param formatInfo Audio format info of the encoded data.
	 */
	explicit EncodedAudioBuffer(const AudioFormatInfo& formatInfo);

	/**
	 * @copydoc constructor
	 *
	 * @param size Number of bytes the buffer will store.
	 * @param formatInfo Audio format info of the encoded data.
	 */
	EncodedAudioBuffer(size_t size, const AudioFormatInfo& formatInfo);

	/**
	 * @copydoc constructor
	 *
	 * @param pData Pointer to the data that the buffer will store (copies the data).
	 * @param size Number of bytes the buffer will store.
	 * @param formatInfo Audio format info of the encoded data.
	 */
	EncodedAudioBuffer(const uint8_t* pData, size_t size, const AudioFormatInfo& formatInfo);

	/** @copydoc copy_constructor */
	EncodedAudioBuffer(const EncodedAudioBuffer&) = delete;

	/** @copydoc move_constructor */
	EncodedAudioBuffer(EncodedAudioBuffer&& rhs) noexcept;

	/** @copydoc destructor */
	virtual ~EncodedAudioBuffer() = default;

	EncodedAudioBuffer& operator=(const EncodedAudioBuffer&) = delete;
	EncodedAudioBuffer& operator=(EncodedAudioBuffer&& rhs) noexcept;
	virtual void Release() override;

	/**
	 * Gets the audio format of the buffer.
	 *
	 */
	const AudioFormatInfo& GetAudioFormatInfo() const;

	/**
	 * Sets the audio format of the buffer.
	 *
	 */
	void SetAudioFormatInfo(const AudioFormatInfo& newFormatInfo);

	/**
	 * Adds encoded audio data to the end of the buffer.
	 *
	 * @param pData Pointer to the encoded data that will be added.
	 * @param size Number of bytes that will be added.
	 */
	void Add(const uint8_t* pData, size_t size);
};
}

#endif
