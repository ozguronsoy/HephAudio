#ifndef HEPHAUDIO_WINDOWS_RECTANGULARWINDOW_H
#define HEPHAUDIO_WINDOWS_RECTANGULARWINDOW_H
#include "HephAudioShared.h"
#include "Window.h"

/** @file */

namespace HephAudio {
/**
 * @brief Generates rectangular window.
 *
 */
class HEPH_API RectangularWindow final : public Window {
public:
	/** @copydoc default_constructor */
	RectangularWindow();

	/** @copydoc Window(size_t) */
	explicit RectangularWindow(size_t size);

	double operator[](size_t n) const override;
};
}

#endif
