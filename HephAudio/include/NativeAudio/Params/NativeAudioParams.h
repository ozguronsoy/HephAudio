#ifndef HEPHAUDIO_NATIVEAUDIO_PARAMS_NATIVEAUDIOPARAMS_H
#define HEPHAUDIO_NATIVEAUDIO_PARAMS_NATIVEAUDIOPARAMS_H
#include "HephAudioShared.h"

/** @file */

namespace HephAudio {
namespace Native {
/**
 * @brief Base class for storing the native audio API specific parameters.
 *
 */
struct HEPH_API NativeAudioParams {
	/** @copydoc destructor */
	virtual ~NativeAudioParams() = default;
};
}
}

#endif
