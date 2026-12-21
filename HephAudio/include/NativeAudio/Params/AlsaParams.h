#ifndef HEPHAUDIO_NATIVEAUDIO_PARAMS_ALSAPARAMS_H
#define HEPHAUDIO_NATIVEAUDIO_PARAMS_ALSAPARAMS_H
#include "HephAudioShared.h"
#if defined(__linux__) && !defined(__ANDROID__)
#include "NativeAudioParams.h"

/** @file */

namespace HephAudio {
namespace Native {
/**
 * @brief Struct for storing the ALSA specific parameters.
 *
 */
struct HEPH_API AlsaParams final : public NativeAudioParams {
	/**
	 * Duration of the render buffer in milliseconds.
	 *
	 */
	double renderBufferDuration_ms;

	/**
	 * Duration of the capture buffer in milliseconds.
	 *
	 */
	double captureBufferDuration_ms;

	/** @copydoc default_constructor */
	AlsaParams() : renderBufferDuration_ms(10), captureBufferDuration_ms(10) {}
};
}
}
#endif

#endif
