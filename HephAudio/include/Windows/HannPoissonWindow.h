#ifndef HEPHAUDIO_WINDOWS_HANNPOISSONWINDOW_H
#define HEPHAUDIO_WINDOWS_HANNPOISSONWINDOW_H
#include "HephAudioShared.h"
#include "Window.h"

/** @file */

namespace HephAudio {
/**
 * @brief Generates Hann-Poisson window.
 *
 */
class HEPH_API HannPoissonWindow final : public Window {
private:
	double N;

public:
	/** Controls the window shape. */
	double alpha;

public:
	/** @copydoc default_constructor */
	HannPoissonWindow();

	/** @copydoc Window(size_t) */
	explicit HannPoissonWindow(size_t size);

	/**
	 * @copydoc Window(size_t)
	 *
	 * @param alpha @copydetails alpha
	 */
	HannPoissonWindow(size_t size, double alpha);

	double operator[](size_t n) const override;
	void SetSize(size_t newSize) override;
};
}

#endif
