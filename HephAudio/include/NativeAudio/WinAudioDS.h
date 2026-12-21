#ifndef HEPHAUDIO_NATIVEAUDIO_WINAUDIODS_H
#define HEPHAUDIO_NATIVEAUDIO_WINAUDIODS_H
#ifdef _WIN32
#include "HephAudioShared.h"
#include "NativeAudio.h"
#include "WinAudioBase.h"
#include <dsound.h>

/** @file */

namespace HephAudio {
namespace Native {
/**
 * @brief Uses DirectSound.
 *
 */
class HEPH_API WinAudioDS final : public WinAudioBase {
public:
	using NativeAudio::InitializeRender;
	using NativeAudio::InitializeCapture;

private:
	HWND hwnd;

public:
	/** @copydoc default_constructor */
	WinAudioDS();

	WinAudioDS(const WinAudioDS&) = delete;
	WinAudioDS& operator=(const WinAudioDS&) = delete;

	/** @copydoc destructor */
	~WinAudioDS();

	void SetMasterVolume(double volume) override;
	double GetMasterVolume() const override;
	void InitializeRender(AudioDevice* device, AudioFormatInfo format) override;
	void StopRendering() override;
	void InitializeCapture(AudioDevice* device, AudioFormatInfo format) override;
	void StopCapturing() override;
	void GetNativeParams(NativeAudioParams& nativeParams) const override;
	void SetNativeParams(const NativeAudioParams& nativeParams) override;

private:
	bool EnumerateAudioDevices() override;
	void CheckAudioDevices() override;
	void RenderData(GUID deviceId);
	void CaptureData(GUID deviceId);
	static BOOL CALLBACK RenderDeviceEnumerationCallback(
			LPGUID lpGuid, LPCWSTR lpcstrDescription, LPCWSTR lpcstrModule, LPVOID pWinAudioDS);
	static BOOL CALLBACK CaptureDeviceEnumerationCallback(
			LPGUID lpGuid, LPCWSTR lpcstrDescription, LPCWSTR lpcstrModule, LPVOID pWinAudioDS);
	static std::string GuidToString(LPGUID guid);
	static GUID StringToGuid(const std::string& str);
	static void RestrictAudioFormatInfo(AudioFormatInfo& afi, const DSCAPS& dsCaps);
	static void RestrictAudioFormatInfo(AudioFormatInfo& afi, const DSCCAPS& dscCaps);
};
}
}
#endif

#endif
