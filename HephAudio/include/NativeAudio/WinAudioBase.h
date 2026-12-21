#ifndef HEPHAUDIO_NATIVEAUDIO_WINAUDIOBASE_H
#define HEPHAUDIO_NATIVEAUDIO_WINAUDIOBASE_H
#if defined(_WIN32)
#include "HephAudioShared.h"
#include "NativeAudio.h"
#include "AudioEvents/AudioDeviceEventArgs.h"
#include "AudioEvents/AudioCaptureEventArgs.h"
#include "StringHelpers.h"
#include <wrl.h>
#include <mmeapi.h>
#include <mmreg.h>
#include <comdef.h>

/** @file */

namespace HephAudio {
namespace Native {
/**
 * @brief Base class for classes that interact with the Windows audio APIs.
 *
 */
class HEPH_API WinAudioBase : public NativeAudio {
public:
	/** @copydoc default_constructor */
	WinAudioBase();

	WinAudioBase(const WinAudioBase&) = delete;
	WinAudioBase& operator=(const WinAudioBase&) = delete;

	/** @copydoc destructor */
	virtual ~WinAudioBase() = default;

protected:
	/**
	 * Initializes COM.
	 *
	 */
	void InitializeCOM() const;

	/**
	 * Converts WAVEFORMATEXTENSIBLE to AudioFormatInfo.
	 *
	 */
	static AudioFormatInfo WFX2AFI(const WAVEFORMATEXTENSIBLE& wfx);

	/**
	 * Converts AudioFormatInfo to WAVEFORMATEXTENSIBLE.
	 *
	 */
	static WAVEFORMATEXTENSIBLE AFI2WFX(const AudioFormatInfo& afi);

	/**
	 * Gets the COM error message that corresponds to the HRESULT.
	 *
	 */
	static std::string GetComErrorMessage(HRESULT hr);
};
}
}
#endif

#endif
