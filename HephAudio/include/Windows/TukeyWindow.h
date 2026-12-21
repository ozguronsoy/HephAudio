#ifndef HEPHAUDIO_WINDOWS_TUKEYWINDOW_H
#define HEPHAUDIO_WINDOWS_TUKEYWINDOW_H
#include "HephAudioShared.h"
#include "Window.h"

/** @file */

namespace HephAudio {
/**
 * @brief Generates Tukey window.
 *
 */
class HEPH_API TukeyWindow final : public Window {
private:
	double alpha;
	double N;
	double hN;
	double aN;
	double haN;

public:
	/** @copydoc default_constructor */
	TukeyWindow();

	/** @copydoc Window(size_t) */
	explicit TukeyWindow(size_t size);

	/**
	 * @copydoc Window(size_t)
	 *
	 * @param alpha Controls the window shape.
	 */
	TukeyWindow(size_t size, double alpha);

	double operator[](size_t n) const override;
	void SetSize(size_t newSize) override;

	/**
	 * Gets alpha.
	 *
	 */
	double GetAlpha() const;

	/**
	 * Sets alpha.
	 *
	 */
	void SetAlpha(double alpha);
};
}

#endif
