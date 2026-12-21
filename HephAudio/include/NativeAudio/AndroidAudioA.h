#ifndef HEPHAUDIO_NATIVEAUDIO_ANDROIDAUDIOA_H
#define HEPHAUDIO_NATIVEAUDIO_ANDROIDAUDIOA_H
#if defined(__ANDROID__) && (__ANDROID_API__ >= HEPHAUDIO_ANDROID_AAUDIO_MIN_API_LEVEL)
#include "HephAudioShared.h"
#include "AndroidAudioBase.h"
#include "Params/AAudioParams.h"
#include <aaudio/AAudio.h>

/** @file */

namespace HephAudio {
namespace Native {
/**
 * @brief uses AAudio.
 *
 */
class HEPH_API AndroidAudioA final : public AndroidAudioBase {
public:
	using NativeAudio::InitializeRender;
	using NativeAudio::InitializeCapture;

private:
	AAudioParams params;
	AAudioStream* pRenderStream;
	AAudioStream* pCaptureStream;
	size_t renderBufferFrameCount;
	size_t captureBufferFrameCount;
	double masterVolume;

public:
	/** @copydoc default_constructor */
	AndroidAudioA();

	AndroidAudioA(const AndroidAudioA&) = delete;
	AndroidAudioA& operator=(const AndroidAudioA&) = delete;

	/** @copydoc destructor */
	~AndroidAudioA();

	void SetMasterVolume(double volume) override;
	double GetMasterVolume() const override;
	void InitializeRender(AudioDevice* device, AudioFormatInfo format) override;
	void StopRendering() override;
	void InitializeCapture(AudioDevice* device, AudioFormatInfo format) override;
	void StopCapturing() override;
	void GetNativeParams(NativeAudioParams& nativeParams) const override;
	void SetNativeParams(const NativeAudioParams& nativeParams) override;

private:
	double GetFinalAOVolume(AudioObject* pAudioObject) const override;
	static aaudio_data_callback_result_t RenderCallback(
			AAudioStream* stream, void* userData, void* audioData, int32_t numFrames);
	static aaudio_data_callback_result_t CaptureCallback(
			AAudioStream* stream, void* userData, void* audioData, int32_t numFrames);
	static void ErrorCallback(AAudioStream* stream, void* userData, aaudio_result_t error);
};
}
}
#endif

#endif
