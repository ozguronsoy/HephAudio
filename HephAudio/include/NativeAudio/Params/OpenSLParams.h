#ifndef HEPHAUDIO_NATIVEAUDIO_PARAMS_OPENSLPARAMS_H
#define HEPHAUDIO_NATIVEAUDIO_PARAMS_OPENSLPARAMS_H
#if defined(__ANDROID__) && __ANDROID_API__ >= HEPHAUDIO_ANDROID_OPENSL_MIN_API_LEVEL
#include "HephAudioShared.h"
#include "NativeAudioParams.h"
#include <SLES/OpenSLES_Android.h>

/** @file */

namespace HephAudio {
namespace Native {
/**
 * @brief Struct for storing the OpenSL ES specific parameters.
 *
 */
struct HEPH_API OpenSLParams final : public NativeAudioParams {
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
	OpenSLParams() : renderBufferDuration_ms(10), captureBufferDuration_ms(10) {}
};
}
}
#endif

#endif
