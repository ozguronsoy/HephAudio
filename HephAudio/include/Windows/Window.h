#ifndef HEPHAUDIO_WINDOWS_WINDOW_H
#define HEPHAUDIO_WINDOWS_WINDOW_H
#include "HephAudioShared.h"
#include "Buffers/DoubleBuffer.h"

/** @file */

namespace HephAudio {
/**
 * @brief Base class for windows.
 *
 */
class HEPH_API Window {
protected:
	/**
	 * Size of the window.
	 *
	 */
	size_t size;

protected:
	/** @copydoc default_constructor */
	Window();

	/**
	 * @copydoc constructor
	 *
	 * @param size @copydetails size
	 */
	explicit Window(size_t size);

public:
	/** @copydoc destructor */
	virtual ~Window() = default;

	/**
	 * Calculates the sample at index n.
	 *
	 */
	virtual double operator[](size_t n) const = 0;

	/**
	 * Generates a buffer.
	 *
	 */
	Heph::DoubleBuffer GenerateBuffer() const;

	/**
	 * Gets the size of the window.
	 *
	 */
	size_t GetSize() const;

	/**
	 * Sets the size of the window.
	 *
	 */
	virtual void SetSize(size_t newSize);
};
}

#endif
