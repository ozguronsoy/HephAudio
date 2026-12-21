#ifndef HEPHAUDIO_NATIVEAUDIO_NATIVEAUDIO_H
#define HEPHAUDIO_NATIVEAUDIO_NATIVEAUDIO_H
#include "HephAudioShared.h"
#include "AudioDevice.h"
#include "AudioObject.h"
#include "AudioFormatInfo.h"
#include "IAudioDecoder.h"
#include "IAudioEncoder.h"
#include "Params/NativeAudioParams.h"
#include "Event.h"
#include "StringHelpers.h"
#include <memory>
#include <string>
#include <vector>
#include <list>
#include <thread>
#include <mutex>

/** @file */

namespace HephAudio {
namespace Native {
/**
 * @brief Base class for the classes that interact with the native audio APIs.
 *
 */
class HEPH_API NativeAudio {
protected:
	/**
	 * Indicates the device enumeration has failed.
	 *
	 */
	static constexpr bool DEVICE_ENUMERATION_FAIL = false;

	/**
	 * Indicates the device enumeration has succeeded.
	 *
	 */
	static constexpr bool DEVICE_ENUMERATION_SUCCESS = true;

protected:
	/**
	 * Shared pointer to the decoder instance that's used internally.
	 *
	 */
	std::shared_ptr<IAudioDecoder> pAudioDecoder;

	/**
	 * Shared pointer to the encoder instance that's used internally.
	 *
	 */
	std::shared_ptr<IAudioEncoder> pAudioEncoder;

	/**
	 * A list of audio objects.
	 *
	 */
	std::list<AudioObject> audioObjects;

	/**
	 * A list of audio devices present in the system.
	 *
	 */
	std::vector<AudioDevice> audioDevices;

	/**
	 * Unique identifier of the thread that created the current isntance.
	 *
	 */
	std::thread::id mainThreadId;

	/**
	 * The thread that's used for rendering audio data.
	 *
	 */
	std::thread renderThread;

	/**
	 * The thread that's used for capturing audio data.
	 *
	 */
	std::thread captureThread;

	/**
	 * The thread that's used for enumerating audio devices periodically.
	 *
	 */
	std::thread deviceThread;

	/**
	 * Unique identifier of the audio device that's currently being used for rendering.
	 *
	 */
	std::string renderDeviceId;

	/**
	 * Unique identifier of the audio device that's currently being used for capturing.
	 *
	 */
	std::string captureDeviceId;

	/**
	 * Render format.
	 *
	 */
	AudioFormatInfo renderFormat;

	/**
	 * Capture format.
	 *
	 */
	AudioFormatInfo captureFormat;

	/**
	 * Indicates whether the current instance is being destroyed.
	 *
	 */
	bool disposing;

	/**
	 * Indicates whether the current instance is ready for rendering.
	 *
	 */
	bool isRenderInitialized;

	/**
	 * Indicates whether the current instance is ready for capturing.
	 *
	 */
	bool isCaptureInitialized;

	/**
	 * Indicates whether the capture is paused.
	 *
	 */
	bool isCapturePaused;

	/**
	 * Time, in milliseconds, between each device enumeration.
	 *
	 */
	uint32_t deviceEnumerationPeriod_ms;

	/**
	 * To prevent race condition when accessing/enumerating audio devices.
	 *
	 */
	mutable std::mutex audioDevicesMutex;

	/**
	 * To prevent race condition when creating/accessing audio objects.
	 *
	 */
	mutable std::recursive_mutex audioObjectsMutex;

public:
	/**
	 * Raised when an audio device is connected to the device or activated.
	 *
	 */
	Heph::Event OnAudioDeviceAdded;

	/**
	 * Raised when an audio device is disconnected from the device or deactivated.
	 *
	 */
	Heph::Event OnAudioDeviceRemoved;

	/**
	 * Raised when sufficient amount of audio data is captured.
	 *
	 */
	Heph::Event OnCapture;

public:
	/** @copydoc default_constructor */
	NativeAudio();

	NativeAudio(const NativeAudio&) = delete;
	NativeAudio& operator=(const NativeAudio&) = delete;

	/** @copydoc destructor */
	virtual ~NativeAudio() = default;

	/**
	 * Gets the shared pointer to the audio decoder instance.
	 *
	 */
	std::shared_ptr<IAudioDecoder> GetAudioDecoder() const;

	/**
	 * Sets the decoder.
	 *
	 * @param pNewDecoder Shared pointer to the new decoder.
	 */
	void SetAudioDecoder(std::shared_ptr<IAudioDecoder> pNewDecoder);

	/**
	 * Gets the shared pointer to the audio encoder instance.
	 *
	 */
	std::shared_ptr<IAudioEncoder> GetAudioEncoder() const;

	/**
	 * Sets the encoder.
	 *
	 * @param pNewEncoder Shared pointer to the new encoder.
	 */
	void SetAudioEncoder(std::shared_ptr<IAudioEncoder> pNewEncoder);

	/**
	 * Reads the file, then starts playing it.
	 *
	 * @param filePath Path of the file which will be played.
	 * @return Pointer to the audio object instance.
	 */
	AudioObject* Play(const std::filesystem::path& filePath);

	/**
	 * Reads the file, then starts playing it.
	 *
	 * @param filePath Path of the file which will be played.
	 * @param playCount Number of times the file will be played.
	 * @return Pointer to the audio object instance.
	 */
	AudioObject* Play(const std::filesystem::path& filePath, uint32_t playCount);

	/**
	 * Reads the file but does not start playing it.
	 *
	 * @param filePath Path of the file which will be loaded.
	 * @return Pointer to the audio object instance.
	 */
	AudioObject* Load(const std::filesystem::path& filePath);

	/**
	 * Reads the file but does not start playing it.
	 *
	 * @param filePath Path of the file which will be loaded.
	 * @param playCount Number of times the file will be played.
	 * @return Pointer to the audio object instance.
	 */
	AudioObject* Load(const std::filesystem::path& filePath, uint32_t playCount);

	/**
	 * Creates an audio object with the provided buffer info.
	 *
	 * @param name Name for the audio object.
	 * @param bufferFrameCount Number of frames the buffer will have.
	 * @param channelLayout Channel layout of the buffer.
	 * @param sampleRate Sample rate of the buffer.
	 * @return Pointer to the audio object instance.
	 */
	AudioObject* CreateAudioObject(const std::string& name, size_t bufferFrameCount,
			AudioChannelLayout channelLayout, uint32_t sampleRate);

	/**
	 * Destroys the audio object.
	 *
	 * @param pAudioObject Pointer to the object which will be destroyed.
	 * @return True if the object is found and destroyed, otherwise false.
	 */
	bool DestroyAudioObject(AudioObject* pAudioObject);

	/**
	 * Destroys the audio object.
	 *
	 * @param audioObjectId Unique identifier of the object which will be destroyed.
	 * @return True if the object is found and destroyed, otherwise false.
	 */
	bool DestroyAudioObject(const Heph::Guid& audioObjectId);

	/**
	 * Checks whether an audio object exists.
	 *
	 * @param pAudioObject Pointer to the object which will checked.
	 * @return True if the object is found, otherwise false.
	 */
	bool AudioObjectExists(AudioObject* pAudioObject) const;

	/**
	 * Checks whether an audio object exists.
	 *
	 * @param audioObjectId Unique identifier of the object which will be checked.
	 * @return True if the object is found, otherwise false.
	 */
	bool AudioObjectExists(const Heph::Guid& audioObjectId) const;

	/**
	 * Gets the audio object.
	 *
	 * @param index Index of the audio object.
	 * @return Pointer to the audio object if found, otherwise nullptr.
	 */
	AudioObject* GetAudioObject(size_t index);

	/**
	 * Gets the audio object.
	 *
	 * @param audioObjectId Unique identifier of the audio object.
	 * @return Pointer to the audio object if found, otherwise nullptr.
	 */
	AudioObject* GetAudioObject(const Heph::Guid& audioObjectId);

	/**
	 * Gets the first audio object with the provided name.
	 *
	 * @param audioObjectName Name of the audio object.
	 * @return Pointer to the audio object if found, otherwise nullptr.
	 */
	AudioObject* GetAudioObject(const std::string& audioObjectName);

	/**
	 * Gets the number of audio objects currently present.
	 *
	 */
	size_t GetAudioObjectCount() const;

	/**
	 * Resumes capturing.
	 *
	 */
	void ResumeCapture();

	/**
	 * Pauses capturing.
	 *
	 */
	void PauseCapture();

	/**
	 * Checks whether the capturing is paused.
	 *
	 * @return True if paused capturing, otherwise false.
	 */
	bool IsCapturePaused() const;

	/**
	 * Gets the \link NativeAudio::deviceEnumerationPeriod_ms device enumeration period.
	 *
	 */
	uint32_t GetDeviceEnumerationPeriod() const;

	/**
	 * Sets the \link NativeAudio::deviceEnumerationPeriod_ms device enumeration period.
	 *
	 */
	void SetDeviceEnumerationPeriod(uint32_t deviceEnumerationPeriod_ms);

	/**
	 * Sets the master volume.
	 *
	 * @param volume New master volume.
	 * @important Values above 1 may cause distortion.
	 */
	virtual void SetMasterVolume(double volume) = 0;

	/**
	 * Gets the master volume.
	 *
	 */
	virtual double GetMasterVolume() const = 0;

	/**
	 * Gets the audio format used for rendering.
	 *
	 */
	const AudioFormatInfo& GetRenderFormat() const;

	/**
	 * Gets the audio format used for capturing.
	 *
	 */
	const AudioFormatInfo& GetCaptureFormat() const;

	/**
	 * Initializes rendering with the default device and default format.
	 *
	 */
	void InitializeRender();

	/**
	 * Initializes rendering with the default device and the provided format.
	 *
	 * @param channelLayout Channel layout of the render format.
	 * @param sampleRate Sample rate of the render format.
	 */
	void InitializeRender(const AudioChannelLayout& channelLayout, uint32_t sampleRate);

	/**
	 * Initializes rendering with the default device and the provided format.
	 *
	 * @param format Render format.
	 */
	void InitializeRender(AudioFormatInfo format);

	/**
	 * Initializes rendering with the provided device and the provided format.
	 *
	 * @param device Pointer to the audio render device.
	 * @param channelLayout Channel layout of the render format.
	 * @param sampleRate Sample rate of the render format.
	 */
	void InitializeRender(
			AudioDevice* device, const AudioChannelLayout& channelLayout, uint32_t sampleRate);

	/**
	 * Initializes rendering with the provided device and the provided format.
	 *
	 * @param device Pointer to the audio render device.
	 * @param format Render format.
	 */
	virtual void InitializeRender(AudioDevice* device, AudioFormatInfo format) = 0;

	/**
	 * Stops rendering and releases the resources allocated for it.
	 *
	 */
	virtual void StopRendering() = 0;

	/**
	 * Initializes capturing with the default device and default format.
	 *
	 */
	void InitializeCapture();

	/**
	 * Initializes capturing with the default device and the provided format.
	 *
	 * @param channelLayout Channel layout of the capture format.
	 * @param sampleRate Sample rate of the capture format.
	 */
	void InitializeCapture(const AudioChannelLayout& channelLayout, uint32_t sampleRate);

	/**
	 * Initializes capturing with the default device and the provided format.
	 *
	 * @param format Capture format.
	 */
	void InitializeCapture(AudioFormatInfo format);

	/**
	 * Initializes capturing with the provided device and the provided format.
	 *
	 * @param device Pointer to the audio capture device.
	 * @param channelLayout Channel layout of the capture format.
	 * @param sampleRate Sample rate of the capture format.
	 */
	void InitializeCapture(
			AudioDevice* device, const AudioChannelLayout& channelLayout, uint32_t sampleRate);

	/**
	 * Initializes capturing with the provided device and the provided format.
	 *
	 * @param device Pointer to the audio capture device.
	 * @param format Capture format.
	 */
	virtual void InitializeCapture(AudioDevice* device, AudioFormatInfo format) = 0;

	/**
	 * Stops capturing and releases the resources allocated for it.
	 *
	 */
	virtual void StopCapturing() = 0;

	/**
	 * Gets the native API specific parameters.
	 *
	 */
	virtual void GetNativeParams(NativeAudioParams& nativeParams) const = 0;

	/**
	 * Sets the native API specific parameters.
	 *
	 */
	virtual void SetNativeParams(const NativeAudioParams& nativeParams) = 0;

	/**
	 * Gets audio device by id.
	 *
	 */
	AudioDevice GetAudioDeviceById(const std::string& deviceId) const;

	/**
	 * Gets the audio device that's currently being used for rendering.
	 *
	 */
	AudioDevice GetRenderDevice() const;

	/**
	 * Gets the audio device that's currently being used for capturing.
	 *
	 */
	AudioDevice GetCaptureDevice() const;

	/**
	 * Gets the system default render/capture device.
	 *
	 * @param deviceType Type of the device.
	 * Must be either \link AudioDeviceType::Render AudioDeviceType::Render \endlink or \link
	 * AudioDeviceType::Capture AudioDeviceType::Capture \endlink.
	 * @return AudioDevice.
	 */
	AudioDevice GetDefaultAudioDevice(AudioDeviceType deviceType) const;

	/**
	 * Gets the available audio devices of the requested type.
	 *
	 * @param deviceType Type of the audio devices.
	 */
	std::vector<AudioDevice> GetAudioDevices(AudioDeviceType deviceType) const;

protected:
	/**
	 * Enumerates the audio devices.
	 *
	 * @return #DEVICE_ENUMERATION_SUCCESS if succeded, otherwise #DEVICE_ENUMERATION_FAIL.
	 */
	virtual bool EnumerateAudioDevices() = 0;

	/**
	 * Enumerates audio devices periodically.
	 *
	 */
	virtual void CheckAudioDevices();

	/**
	 * Waits for render thread to join.
	 *
	 */
	void JoinRenderThread();

	/**
	 * Waits for capture thread to join.
	 *
	 */
	void JoinCaptureThread();

	/**
	 * Waits for device thread to join.
	 *
	 */
	void JoinDeviceThread();

	/**
	 * Mixes the audio objects that are currently playing into one buffer.
	 *
	 * @param frameCount Number of frames the output buffer will have.
	 */
	EncodedAudioBuffer Mix(uint32_t frameCount);

	/**
	 * Gets the number of audio objects that will are currently playing.
	 *
	 */
	size_t GetAOCountToMix() const;

	/**
	 * Calculates the volume of the audio object.
	 *
	 */
	virtual double GetFinalAOVolume(AudioObject* pAudioObject) const;
};
}
}

#endif
