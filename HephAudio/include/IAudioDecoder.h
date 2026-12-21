#ifndef HEPHAUDIO_IAUDIODECODER_H
#define HEPHAUDIO_IAUDIODECODER_H
#include "HephAudioShared.h"
#include "AudioBuffer.h"
#include "EncodedAudioBuffer.h"
#include <filesystem>

/** @file */

namespace HephAudio {
/**
 * @brief Interface for the audio decoders.
 *
 */
class HEPH_API IAudioDecoder {
protected:
	/**
	 * Path of the file that's being decoded.
	 *
	 */
	std::filesystem::path filePath;

public:
	/** @copydoc destructor */
	virtual ~IAudioDecoder() = default;

	/**
	 * Changes the decoded file.
	 *
	 */
	virtual void ChangeFile(const std::filesystem::path& newFilePath) = 0;

	/**
	 * Closes the file that's being decoded and releases the resources allocated for decoding.
	 *
	 */
	virtual void CloseFile() = 0;

	/**
	 * Checks whether a file is currently open for decoding.
	 *
	 * @return True if a file is currently open, otherwise false.
	 */
	virtual bool IsFileOpen() const = 0;

	/**
	 * Gets the \link HephAudio::AudioFormatInfo AudioFormatInfo \endlink the audio file will be
	 * decoded to.
	 *
	 */
	virtual AudioFormatInfo GetOutputFormatInfo() const = 0;

	/**
	 * Gets the number of audio frames the audio file contains.
	 *
	 */
	virtual size_t GetFrameCount() const = 0;

	/**
	 * Seeks an audio frame in the file.
	 *
	 * @param frameIndex Index of the audio frame.
	 * @return True if the frame is found, otherwise false.
	 *
	 */
	virtual bool Seek(size_t frameIndex) = 0;

	/**
	 * Decodes the audio file.
	 *
	 */
	virtual AudioBuffer Decode() = 0;

	/**
	 * Decodes the audio file.
	 *
	 * @param frameCount Number of frames to decode.
	 *
	 */
	virtual AudioBuffer Decode(size_t frameCount) = 0;

	/**
	 * Decodes the specified portion of the audio file.
	 *
	 * @param frameIndex Index of the first frame that will be decoded.
	 * @param frameCount Number of frames to decode.
	 *
	 */
	virtual AudioBuffer Decode(size_t frameIndex, size_t frameCount) = 0;

	/**
	 * Decodes the encoded audio data in the memory.
	 *
	 * @param encodedBuffer The buffer that contains the encoded audio data.
	 *
	 */
	virtual AudioBuffer Decode(const EncodedAudioBuffer& encodedBuffer) = 0;
};
}

#endif
