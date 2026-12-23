#if defined(__APPLE__)
#include "NativeAudio/AppleAudio.h"
#include "ConsoleLogger.h"
#include "Stopwatch.h"
#include "StringHelpers.h"
#include "Exceptions/ExternalException.h"
#include "Exceptions/InvalidArgumentException.h"
#include "Exceptions/NotFoundException.h"
#include "Exceptions/NotImplementedException.h"
#include <CoreFoundation/CFString.h>
#include <algorithm>
#include <cstring>
#include <vector>

#if !defined(MAC_OS_VERSION_12_0)
#define kAudioObjectPropertyElementMain kAudioObjectPropertyElementMaster
#endif

#define APPLE_ENUMERATE_DEVICE_EXCPT(r, appleAudio, method, message) \
	result = r; \
	if (result != kAudioHardwareNoError) { \
		HEPH_RAISE_EXCEPTION(appleAudio, \
				ExternalException(method, message, "CoreAudio", StringHelpers::ToString(result))); \
		return NativeAudio::DEVICE_ENUMERATION_FAIL; \
	}
#define APPLE_EXCPT(r, appleAudio, method, message) \
	result = r; \
	if (result != kAudioHardwareNoError) { \
		HEPH_RAISE_AND_THROW_EXCEPTION(appleAudio, \
				ExternalException(method, message, "CoreAudio", StringHelpers::ToString(result))); \
	}

using namespace Heph;

namespace HephAudio {
namespace Native {
AppleAudio::AppleAudio() : NativeAudio(), renderProcID(nullptr), captureProcID(nullptr) {
	this->EnumerateAudioDevices();
	this->deviceThread = std::thread(&AppleAudio::CheckAudioDevices, this);
}
AppleAudio::~AppleAudio() {
	HEPH_SW_RESET;
	HEPHAUDIO_LOG("Destructing AppleAudio...", HEPH_CL_INFO);

	disposing = true;

	JoinDeviceThread();

	if (renderProcID != nullptr) {
		const AudioDeviceID deviceID = StringHelpers::StringToU32(renderDeviceId);
		AudioDeviceStop(deviceID, renderProcID);
		AudioDeviceDestroyIOProcID(deviceID, renderProcID);
	}

	if (captureProcID != nullptr) {
		const AudioDeviceID deviceID = StringHelpers::StringToU32(captureDeviceId);
		AudioDeviceStop(deviceID, captureProcID);
		AudioDeviceDestroyIOProcID(deviceID, captureProcID);
	}

	HEPHAUDIO_LOG("AppleAudio destructed in " + StringHelpers::ToString(HEPH_SW_DT_MS, 4) + " ms.",
			HEPH_CL_INFO);
}
void AppleAudio::SetMasterVolume(double volume) {
	if (isRenderInitialized) {
		const AudioDeviceID deviceID = StringHelpers::StringToU32(renderDeviceId);
		const Float32 v32 = volume;
		AudioObjectPropertyAddress address = { kAudioDevicePropertyVolumeScalar,
			kAudioObjectPropertyScopeOutput, kAudioObjectPropertyElementMain };

		// Devices without a main volume control have one per channel.
		if (AudioObjectSetPropertyData(deviceID, &address, 0, nullptr, sizeof(Float32), &v32) !=
				kAudioHardwareNoError) {
			address.mElement = 1;
			while (AudioObjectSetPropertyData(deviceID, &address, 0, nullptr, sizeof(Float32),
						   &v32) == kAudioHardwareNoError) {
				address.mElement++;
			}
		}
	}
}
double AppleAudio::GetMasterVolume() const {
	if (isRenderInitialized) {
		const AudioDeviceID deviceID = StringHelpers::StringToU32(renderDeviceId);
		AudioObjectPropertyAddress address = { kAudioDevicePropertyVolumeScalar,
			kAudioObjectPropertyScopeOutput, kAudioObjectPropertyElementMain };
		UInt32 size = sizeof(Float32);
		Float32 volume;
		OSStatus result;

		if (!AudioObjectHasProperty(deviceID, &address)) {
			address.mElement = 1;
		}

		APPLE_EXCPT(AudioObjectGetPropertyData(deviceID, &address, 0, nullptr, &size, &volume),
				this, HEPH_FUNC, "An error occurred while getting the master volume.");

		return volume;
	}
	return -1.0;
}
void AppleAudio::InitializeRender(AudioDevice* device, AudioFormatInfo format) {
	HEPH_SW_RESET;
	HEPHAUDIO_LOG(device == nullptr ? "Initializing render with the default device..."
									: ("Initializing render (" + device->name + ")..."),
			HEPH_CL_INFO);

	StopRendering();

	OSStatus result;

	renderDeviceId =
			device != nullptr ? device->id : GetDefaultAudioDevice(AudioDeviceType::Render).id;
	const AudioDeviceID deviceID = StringHelpers::StringToU32(renderDeviceId);

	renderFormat = SetStreamFormat(deviceID, kAudioObjectPropertyScopeOutput, format);

	APPLE_EXCPT(
			AudioDeviceCreateIOProcID(deviceID, &AppleAudio::RenderCallback, this, &renderProcID),
			this, HEPH_FUNC, "An error occurred while creating the IO proc.");
	APPLE_EXCPT(AudioDeviceStart(deviceID, renderProcID), this, HEPH_FUNC,
			"An error occurred while starting the audio device.");

	isRenderInitialized = true;

	HEPHAUDIO_LOG("Render initialized in " + StringHelpers::ToString(HEPH_SW_DT_MS, 4) + " ms.",
			HEPH_CL_INFO);
}
void AppleAudio::StopRendering() {
	if (isRenderInitialized) {
		const AudioDeviceID deviceID = StringHelpers::StringToU32(renderDeviceId);
		OSStatus result;
		isRenderInitialized = false;
		renderDeviceId = "";
		APPLE_EXCPT(AudioDeviceStop(deviceID, renderProcID), this, HEPH_FUNC,
				"An error occurred while stopping the render.");
		APPLE_EXCPT(AudioDeviceDestroyIOProcID(deviceID, renderProcID), this, HEPH_FUNC,
				"An error occurred while destroying the IO proc.");
		renderProcID = nullptr;
		HEPHAUDIO_LOG("Stopped rendering.", HEPH_CL_INFO);
	}
}
void AppleAudio::InitializeCapture(AudioDevice* device, AudioFormatInfo format) {
	HEPH_SW_RESET;
	HEPHAUDIO_LOG(device == nullptr ? "Initializing capture with the default device..."
									: ("Initializing capture (" + device->name + ")..."),
			HEPH_CL_INFO);

	StopCapturing();

	OSStatus result;

	captureDeviceId =
			device != nullptr ? device->id : GetDefaultAudioDevice(AudioDeviceType::Capture).id;
	const AudioDeviceID deviceID = StringHelpers::StringToU32(captureDeviceId);

	captureFormat = SetStreamFormat(deviceID, kAudioObjectPropertyScopeInput, format);

	APPLE_EXCPT(
			AudioDeviceCreateIOProcID(deviceID, &AppleAudio::CaptureCallback, this, &captureProcID),
			this, HEPH_FUNC, "An error occurred while creating the IO proc.");
	APPLE_EXCPT(AudioDeviceStart(deviceID, captureProcID), this, HEPH_FUNC,
			"An error occurred while starting the audio device.");

	isCaptureInitialized = true;

	HEPHAUDIO_LOG("Capture initialized in " + StringHelpers::ToString(HEPH_SW_DT_MS, 4) + " ms.",
			HEPH_CL_INFO);
}
void AppleAudio::StopCapturing() {
	if (isCaptureInitialized) {
		const AudioDeviceID deviceID = StringHelpers::StringToU32(captureDeviceId);
		OSStatus result;
		isCaptureInitialized = false;
		captureDeviceId = "";
		APPLE_EXCPT(AudioDeviceStop(deviceID, captureProcID), this, HEPH_FUNC,
				"An error occurred while stopping the capture.");
		APPLE_EXCPT(AudioDeviceDestroyIOProcID(deviceID, captureProcID), this, HEPH_FUNC,
				"An error occurred while destroying the IO proc.");
		captureProcID = nullptr;
		HEPHAUDIO_LOG("Stopped capturing.", HEPH_CL_INFO);
	}
}
void AppleAudio::GetNativeParams(NativeAudioParams& nativeParams) const {
	HEPH_RAISE_AND_THROW_EXCEPTION(this, NotImplementedException(HEPH_FUNC, "Not implemented."));
}
void AppleAudio::SetNativeParams(const NativeAudioParams& nativeParams) {
	HEPH_RAISE_AND_THROW_EXCEPTION(this, NotImplementedException(HEPH_FUNC, "Not implemented."));
}
bool AppleAudio::EnumerateAudioDevices() {
	const AudioObjectPropertyScope scopes[2] = { kAudioObjectPropertyScopeOutput,
		kAudioObjectPropertyScopeInput };
	AudioObjectID defaultDeviceIDs[2] = { kAudioObjectUnknown, kAudioObjectUnknown };
	AudioObjectPropertyAddress address = { kAudioHardwarePropertyDefaultOutputDevice,
		kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain };
	OSStatus result;
	UInt32 size = sizeof(AudioObjectID);

	APPLE_ENUMERATE_DEVICE_EXCPT(AudioObjectGetPropertyData(kAudioObjectSystemObject, &address, 0,
										 nullptr, &size, &defaultDeviceIDs[0]),
			this, HEPH_FUNC, "An error occurred while getting the default audio render device.");

	address.mSelector = kAudioHardwarePropertyDefaultInputDevice;
	size = sizeof(AudioObjectID);
	APPLE_ENUMERATE_DEVICE_EXCPT(AudioObjectGetPropertyData(kAudioObjectSystemObject, &address, 0,
										 nullptr, &size, &defaultDeviceIDs[1]),
			this, HEPH_FUNC, "An error occurred while getting the default audio capture device.");

	address.mSelector = kAudioHardwarePropertyDevices;
	APPLE_ENUMERATE_DEVICE_EXCPT(
			AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &address, 0, nullptr, &size),
			this, HEPH_FUNC, "An error occurred while enumerating the audio devices.");
	std::vector<AudioObjectID> deviceIDs(size / sizeof(AudioObjectID));
	APPLE_ENUMERATE_DEVICE_EXCPT(AudioObjectGetPropertyData(kAudioObjectSystemObject, &address, 0,
										 nullptr, &size, deviceIDs.data()),
			this, HEPH_FUNC, "An error occurred while enumerating the audio devices.");
	deviceIDs.resize(size / sizeof(AudioObjectID));

	for (const AudioObjectID deviceID : deviceIDs) {
		CFStringRef cfName = nullptr;
		address = { kAudioObjectPropertyName, kAudioObjectPropertyScopeGlobal,
			kAudioObjectPropertyElementMain };
		size = sizeof(CFStringRef);
		APPLE_ENUMERATE_DEVICE_EXCPT(
				AudioObjectGetPropertyData(deviceID, &address, 0, nullptr, &size, &cfName), this,
				HEPH_FUNC, "An error occurred while getting the device name.");

		std::string name(CFStringGetMaximumSizeForEncoding(
								 CFStringGetLength(cfName), kCFStringEncodingUTF8) +
						1,
				'\0');
		CFStringGetCString(cfName, name.data(), name.size(), kCFStringEncodingUTF8);
		CFRelease(cfName);
		name.resize(strlen(name.c_str()));

		for (size_t i = 0; i < 2; ++i) {
			address = { kAudioDevicePropertyStreams, scopes[i], kAudioObjectPropertyElementMain };
			APPLE_ENUMERATE_DEVICE_EXCPT(
					AudioObjectGetPropertyDataSize(deviceID, &address, 0, nullptr, &size), this,
					HEPH_FUNC, "An error occurred while getting the device streams.");

			if (size > 0) {
				AudioDevice device;
				device.id = StringHelpers::ToString((uint32_t)deviceID);
				device.name = name;
				device.type = i == 0 ? AudioDeviceType::Render : AudioDeviceType::Capture;
				device.isDefault = deviceID == defaultDeviceIDs[i];
				this->audioDevices.push_back(device);
			}
		}
	}

	return NativeAudio::DEVICE_ENUMERATION_SUCCESS;
}
AudioFormatInfo AppleAudio::SetStreamFormat(AudioDeviceID deviceID, AudioObjectPropertyScope scope,
		const AudioFormatInfo& format) const {
	AudioObjectPropertyAddress address = { kAudioDevicePropertyStreams, scope,
		kAudioObjectPropertyElementMain };
	AudioStreamID streamID;
	UInt32 size = sizeof(AudioStreamID);
	OSStatus result;

	APPLE_EXCPT(AudioObjectGetPropertyData(deviceID, &address, 0, nullptr, &size, &streamID), this,
			HEPH_FUNC, "An error occurred while getting the device streams.");
	if (size == 0) {
		HEPH_RAISE_AND_THROW_EXCEPTION(
				this, NotFoundException(HEPH_FUNC, "The audio device has no streams."));
	}

	address = { kAudioStreamPropertyAvailableVirtualFormats, kAudioObjectPropertyScopeGlobal,
		kAudioObjectPropertyElementMain };
	APPLE_EXCPT(AudioObjectGetPropertyDataSize(streamID, &address, 0, nullptr, &size), this,
			HEPH_FUNC, "An error occurred while getting the supported formats.");
	std::vector<AudioStreamRangedDescription> formats(size / sizeof(AudioStreamRangedDescription));
	APPLE_EXCPT(AudioObjectGetPropertyData(streamID, &address, 0, nullptr, &size, formats.data()),
			this, HEPH_FUNC, "An error occurred while getting the supported formats.");
	formats.resize(size / sizeof(AudioStreamRangedDescription));
	if (formats.empty()) {
		HEPH_RAISE_AND_THROW_EXCEPTION(
				this, NotFoundException(HEPH_FUNC, "The audio device has no supported formats."));
	}

	// Pick the closest supported format.
	AudioStreamBasicDescription target;
	ToStreamDesc(format, target);
	const AudioStreamRangedDescription* pBest = formats.data();
	int bestScore = -1;
	for (const AudioStreamRangedDescription& candidate : formats) {
		const AudioStreamBasicDescription& desc = candidate.mFormat;
		const int score = (target.mSampleRate >= candidate.mSampleRateRange.mMinimum &&
								  target.mSampleRate <= candidate.mSampleRateRange.mMaximum) *
						4 +
				(desc.mChannelsPerFrame == target.mChannelsPerFrame) * 2 +
				(desc.mFormatID == target.mFormatID &&
						desc.mBitsPerChannel == target.mBitsPerChannel &&
						(desc.mFormatFlags & kAudioFormatFlagIsFloat) ==
								(target.mFormatFlags & kAudioFormatFlagIsFloat));
		if (score > bestScore) {
			pBest = &candidate;
			bestScore = score;
		}
	}

	AudioStreamBasicDescription streamDesc = pBest->mFormat;
	streamDesc.mSampleRate = std::clamp(
			target.mSampleRate, pBest->mSampleRateRange.mMinimum, pBest->mSampleRateRange.mMaximum);

	address.mSelector = kAudioStreamPropertyVirtualFormat;
	APPLE_EXCPT(AudioObjectSetPropertyData(
						streamID, &address, 0, nullptr, sizeof(streamDesc), &streamDesc),
			this, HEPH_FUNC, "An error occurred while setting the stream format.");

	AudioFormatInfo streamFormat;
	FromStreamDesc(streamFormat, streamDesc);
	return streamFormat;
}
void AppleAudio::ToStreamDesc(
		const AudioFormatInfo& format, AudioStreamBasicDescription& streamDesc) const {
	streamDesc.mSampleRate = format.sampleRate;
	streamDesc.mBitsPerChannel = format.bitsPerSample;
	streamDesc.mChannelsPerFrame = format.channelLayout.count;
	streamDesc.mBytesPerFrame = format.FrameSize();
	streamDesc.mFramesPerPacket = 1;
	streamDesc.mBytesPerPacket = streamDesc.mBytesPerFrame * streamDesc.mFramesPerPacket;
	streamDesc.mReserved = 0;
	streamDesc.mFormatFlags =
			(AudioFormatFlags)kAudioFormatFlagsNativeEndian | kAudioFormatFlagIsPacked;

	switch (format.formatTag) {
	case HEPHAUDIO_FORMAT_TAG_PCM: {
		streamDesc.mFormatID = kAudioFormatLinearPCM;
		if (format.bitsPerSample != 8) {
			streamDesc.mFormatFlags |= kAudioFormatFlagIsSignedInteger;
		}
	} break;
	case HEPHAUDIO_FORMAT_TAG_IEEE_FLOAT:
		streamDesc.mFormatID = kAudioFormatLinearPCM;
		streamDesc.mFormatFlags |= kAudioFormatFlagIsFloat;
		break;
	case HEPHAUDIO_FORMAT_TAG_ALAW:
		streamDesc.mFormatID = kAudioFormatALaw;
		break;
	case HEPHAUDIO_FORMAT_TAG_MULAW:
		streamDesc.mFormatID = kAudioFormatULaw;
		break;
	case HEPHAUDIO_FORMAT_TAG_FLAC:
		streamDesc.mFormatID = kAudioFormatFLAC;
		break;
	case HEPHAUDIO_FORMAT_TAG_ALAC:
		streamDesc.mFormatID = kAudioFormatAppleLossless;
		break;
	case HEPHAUDIO_FORMAT_TAG_MP3:
		streamDesc.mFormatID = kAudioFormatMPEGLayer3;
		break;
	case HEPHAUDIO_FORMAT_TAG_AAC:
		streamDesc.mFormatID = kAudioFormatMPEG4AAC;
		break;
	case HEPHAUDIO_FORMAT_TAG_OPUS:
		streamDesc.mFormatID = kAudioFormatOpus;
		break;
	default:
		HEPH_RAISE_AND_THROW_EXCEPTION(
				this, InvalidArgumentException(HEPH_FUNC, "Invalid audio format."));
	}
}
void AppleAudio::FromStreamDesc(
		AudioFormatInfo& format, const AudioStreamBasicDescription& streamDesc) const {
	format.sampleRate = streamDesc.mSampleRate;
	format.bitsPerSample = streamDesc.mBitsPerChannel;
	format.channelLayout = AudioChannelLayout::DefaultChannelLayout(streamDesc.mChannelsPerFrame);

	switch (streamDesc.mFormatID) {
	case kAudioFormatLinearPCM:
		format.formatTag =
				((streamDesc.mFormatFlags & kAudioFormatFlagIsFloat) == kAudioFormatFlagIsFloat)
				? HEPHAUDIO_FORMAT_TAG_IEEE_FLOAT
				: HEPHAUDIO_FORMAT_TAG_PCM;
		break;
	case kAudioFormatALaw:
		format.formatTag = HEPHAUDIO_FORMAT_TAG_ALAW;
		break;
	case kAudioFormatULaw:
		format.formatTag = HEPHAUDIO_FORMAT_TAG_MULAW;
		break;
	case kAudioFormatFLAC:
		format.formatTag = HEPHAUDIO_FORMAT_TAG_FLAC;
		break;
	case kAudioFormatAppleLossless:
		format.formatTag = HEPHAUDIO_FORMAT_TAG_ALAC;
		break;
	case kAudioFormatMPEGLayer3:
		format.formatTag = HEPHAUDIO_FORMAT_TAG_MP3;
		break;
	case kAudioFormatMPEG4AAC:
		format.formatTag = HEPHAUDIO_FORMAT_TAG_AAC;
		break;
	case kAudioFormatOpus:
		format.formatTag = HEPHAUDIO_FORMAT_TAG_OPUS;
		break;
	default:
		HEPH_RAISE_AND_THROW_EXCEPTION(
				this, InvalidArgumentException(HEPH_FUNC, "Invalid audio format."));
	}

	format.bitRate = AudioFormatInfo::CalculateBitrate(format);
}
OSStatus AppleAudio::RenderCallback(AudioDeviceID device, const AudioTimeStamp* now,
		const AudioBufferList* indata, const AudioTimeStamp* intime, AudioBufferList* outdata,
		const AudioTimeStamp* outtime, void* udata) {
	AppleAudio* appleAudio = (AppleAudio*)udata;
	if (!appleAudio->disposing && appleAudio->isRenderInitialized && outdata->mNumberBuffers > 0) {
		::AudioBuffer& buffer = outdata->mBuffers[0];
		const size_t frameSize = appleAudio->renderFormat.FrameSize();
		const size_t frameCount = buffer.mDataByteSize / frameSize;
		const EncodedAudioBuffer mixedBuffer = appleAudio->Mix(frameCount);
		memcpy(buffer.mData, mixedBuffer.begin(), frameCount * frameSize);
	}
	return kAudioHardwareNoError;
}
OSStatus AppleAudio::CaptureCallback(AudioDeviceID device, const AudioTimeStamp* now,
		const AudioBufferList* indata, const AudioTimeStamp* intime, AudioBufferList* outdata,
		const AudioTimeStamp* outtime, void* udata) {
	AppleAudio* appleAudio = (AppleAudio*)udata;
	if (!appleAudio->disposing && appleAudio->isCaptureInitialized &&
			!appleAudio->isCapturePaused && appleAudio->OnCapture && indata->mNumberBuffers > 0) {
		const ::AudioBuffer& buffer = indata->mBuffers[0];
		const size_t frameSize = appleAudio->captureFormat.FrameSize();
		const size_t byteCount = buffer.mDataByteSize / frameSize * frameSize;
		const EncodedAudioBuffer encodedBuffer(
				(const uint8_t*)buffer.mData, byteCount, appleAudio->captureFormat);

		AudioBuffer capturedBuffer = appleAudio->pAudioDecoder->Decode(encodedBuffer);
		AudioCaptureEventArgs captureEventArgs(appleAudio, capturedBuffer);
		appleAudio->OnCapture(&captureEventArgs, nullptr);
	}
	return kAudioHardwareNoError;
}
}
}
#endif
