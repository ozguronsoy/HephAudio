#ifndef HEPHAUDIO_IAUDIOENCODER_H
#define HEPHAUDIO_IAUDIOENCODER_H
#include "HephAudioShared.h"
#include "AudioBuffer.h"
#include "EncodedAudioBuffer.h"
#include <filesystem>

/** @file */

namespace HephAudio {
/**
 * @brief Interface for the audio encoders.
 *
 */
class HEPH_API IAudioEncoder {
protected:
	/**
	 * Path of the file that will store the encoded audio data.
	 *
	 */
	std::filesystem::path filePath;

public:
	/** @copydoc destructor */
	virtual ~IAudioEncoder() = default;

	/**
	 * Changes the file that will store the encoded audio data.
	 *
	 * @param outputFormatInfo Target format.
	 * @param overwrite Indicates whether to write over the file if it already exists.
	 */
	virtual void ChangeFile(const std::filesystem::path& newAudioFilePath,
			const AudioFormatInfo& outputFormatInfo, bool overwrite) = 0;

	/**
	 * Closes the file and releases the resources allocated for encoding.
	 *
	 */
	virtual void CloseFile() = 0;

	/**
	 * Checks whether a file is currently open.
	 *
	 * @return True if a file is currently open, otherwise false.
	 */
	virtual bool IsFileOpen() const = 0;

	/**
	 * Encodes the provided audio data and writes it to the file.
	 *
	 */
	virtual void Encode(const AudioBuffer& bufferToEncode) = 0;

	/**
	 * Encodes the provided audio data and writes it to the \a outputBuffer.
	 *
	 * @param inputBuffer The buffer that contains the audio data that will be encoded.
	 * @param outputBuffer The buffer that will store the encoded audio data.
	 */
	virtual void Encode(const AudioBuffer& inputBuffer, EncodedAudioBuffer& outputBuffer) = 0;

	/**
	 * Transcodes the provided audio data and writes it to the \a outputBuffer.
	 *
	 * @param inputBuffer The buffer that contains the audio data that will be transcoded.
	 * @param outputBuffer The buffer that will store the transcoded audio data.
	 */
	virtual void Transcode(
			const EncodedAudioBuffer& inputBuffer, EncodedAudioBuffer& outputBuffer) = 0;
};
}

#endif
