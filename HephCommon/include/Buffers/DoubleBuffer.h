#ifndef HEPHCOMMON_BUFFERS_DOUBLEBUFFER_H
#define HEPHCOMMON_BUFFERS_DOUBLEBUFFER_H
#include "HephShared.h"
#include "ArithmeticBuffer.h"

/** @file */

namespace Heph {
/**
 * @brief buffer for storing doubles.
 *
 */
class HEPH_API DoubleBuffer final : public SignedArithmeticBuffer<DoubleBuffer, double> {
public:
	/** @copydoc BufferBase::BufferBase() */
	DoubleBuffer();

	/** @copydoc BufferBase::BufferBase(size_t) */
	explicit DoubleBuffer(size_t size);

	/** @copydoc BufferBase::BufferBase(size_t,BufferFlags) */
	DoubleBuffer(size_t size, BufferFlags flags);

	/** @copydoc BufferBase::BufferBase(const std::initializer_list<Tdata>& rhs) */
	DoubleBuffer(const std::initializer_list<double>& rhs);

	/** @copydoc BufferBase::BufferBase(const BufferBase& rhs) */
	DoubleBuffer(const DoubleBuffer& rhs);

	/** @copydoc BufferBase::BufferBase(BufferBase&& rhs) */
	DoubleBuffer(DoubleBuffer&& rhs) noexcept;

	DoubleBuffer& operator=(const std::initializer_list<double>& rhs);
	DoubleBuffer& operator=(const DoubleBuffer& rhs);
	DoubleBuffer& operator=(DoubleBuffer&& rhs) noexcept;
};
}

#endif
