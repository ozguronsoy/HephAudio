#ifndef HEPHAUDIO_AUDIOPLAYLIST_H
#define HEPHAUDIO_AUDIOPLAYLIST_H
#include "HephAudioShared.h"
#include "AudioStream.h"
#include "AudioEvents/AudioRenderEventArgs.h"
#include "AudioEvents/AudioRenderEventResult.h"
#include "AudioEvents/AudioFinishedPlayingEventArgs.h"
#include "EventArgs.h"
#include "EventResult.h"
#include <string>
#include <vector>

/** @file */

/**
 * The key to find the \link HephAudio::AudioPlaylist AudioPlaylist \endlink instance when handling
 * events.
 *
 */
#define HEPHAUDIO_PLAYLIST_EVENT_USER_ARG_KEY "audio_playlist"

namespace HephAudio {
/**
 * @brief Class for creating playlists.
 * Uses \link HephAudio::AudioStream AudioStream \endlink internally to play the files.
 *
 */
class HEPH_API AudioPlaylist final {
private:
	AudioStream stream;
	std::vector<std::filesystem::path> files;

public:
	/**
	 * @copydoc constructor
	 *
	 * @param pNativeAudio Shared pointer to the native audio instance that will be used for playing
	 * the files.
	 *
	 */
	AudioPlaylist(std::shared_ptr<Native::NativeAudio> pNativeAudio);
	/**
	 * @copydoc constructor
	 *
	 * @param audio The audio instance that will be used for playing the files.
	 *
	 */
	AudioPlaylist(Audio& audio);

	/**
	 * @copydoc constructor
	 *
	 * @param pNativeAudio Shared pointer to the native audio instance that will be used for playing
	 * the files.
	 * @param files File paths.
	 *
	 */
	AudioPlaylist(std::shared_ptr<Native::NativeAudio> pNativeAudio,
			const std::vector<std::filesystem::path>& files);

	/**
	 * @copydoc constructor
	 *
	 * @param audio The audio instance that will be used for playing the files.
	 * @param files File paths.
	 *
	 */
	AudioPlaylist(Audio& audio, const std::vector<std::filesystem::path>& files);

	AudioPlaylist(const AudioPlaylist&) = delete;

	/** @copydoc move_constructor */
	AudioPlaylist(AudioPlaylist&& rhs) noexcept;

	AudioPlaylist& operator=(const AudioPlaylist&) = delete;
	AudioPlaylist& operator=(const std::filesystem::path& rhs);
	AudioPlaylist& operator=(const std::vector<std::filesystem::path>& rhs);
	AudioPlaylist& operator=(AudioPlaylist&& rhs) noexcept;

	/**
	 * Gets the number of files present in the playlist.
	 *
	 */
	size_t Size() const;

	/**
	 * Gets the shared pointer to the native audio instance that's used for playing the files.
	 *
	 */
	std::shared_ptr<Native::NativeAudio> GetNativeAudio() const;

	/**
	 * Gets the pointer to the audio object instance that's created to play audio data.
	 *
	 */
	AudioObject* GetAudioObject() const;

	/**
	 * Starts (resumes) playing the files.
	 *
	 */
	void Start();

	/**
	 * Stops (pauses) playing the files.
	 *
	 */
	void Stop();

	/**
	 * Adds a file to the end of the playlist.
	 *
	 * @param filePath Path of the file that will be added to the playlist.
	 */
	void Add(const std::filesystem::path& filePath);

	/**
	 * Adds multiple files to the end of the playlist.
	 *
	 * @param files File paths.
	 */
	void Add(const std::vector<std::filesystem::path>& files);

	/**
	 * Inserts the provided file to the playlist.
	 *
	 * @param filePath Path of the file that will be added to the playlist.
	 * @param index Position of the new file within the playlist.
	 */
	void Insert(const std::filesystem::path& filePath, size_t index);

	/**
	 * Inserts the provided files to the playlist.
	 *
	 * @param files File paths.
	 * @param index Position of the new files within the playlist.
	 */
	void Insert(const std::vector<std::filesystem::path>& files, size_t index);

	/**
	 * Removes the file at the provided index.
	 *
	 * @param index Index of the file to be removed.
	 */
	void Remove(size_t index);

	/**
	 * Removes the files at the provided index.
	 *
	 * @param index Index of the first file to be removed.
	 * @param count Number of files to remove.
	 */
	void Remove(size_t index, size_t count);

	/**
	 * Removes the file with the provided path.
	 *
	 */
	void Remove(const std::filesystem::path& filePath);

	/**
	 * Skips to the next file.
	 *
	 */
	void Skip();

	/**
	 * Skips the first <b>n</b> files.
	 *
	 * @param n Number of files to skip.
	 */
	void Skip(size_t n);

	/**
	 * Removes all files from the playlist.
	 *
	 */
	void Clear();

private:
	void ChangeFile();
	static void OnFinishedPlaying(const Heph::EventParams& eventParams);
};
}

#endif
