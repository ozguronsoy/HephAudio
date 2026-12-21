#ifndef HEPHAUDIO_WINDOWS_BARTLETTHANNWINDOW_H
#define HEPHAUDIO_WINDOWS_BARTLETTHANNWINDOW_H
#include "HephAudioShared.h"
#include "Window.h"

/** @file */

namespace HephAudio {
/**
 * @brief Generates Bartlett-Hann window.
 *
 */
class HEPH_API BartlettHannWindow final : public Window {
private:
	double N;

public:
	/** @copydoc default_constructor */
	BartlettHannWindow();

	/** @copydoc Window(size_t) */
	explicit BartlettHannWindow(size_t size);

	double operator[](size_t n) const override;
	void SetSize(size_t newSize) override;
};
}

#endif
