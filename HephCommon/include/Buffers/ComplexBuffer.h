#ifndef HEPHCOMMON_BUFFERS_COMPLEXBUFFER_H
#define HEPHCOMMON_BUFFERS_COMPLEXBUFFER_H
#include "HephShared.h"
#include "Buffers/DoubleBuffer.h"
#include <complex>
#include <initializer_list>

/** @file */

namespace Heph {
/**
 * @brief Buffer for storing complex numbers.
 *
 */
// The double operators must come before the complex ones. Otherwise doubles convert to
// std::complex<double> and match the complex operators while ComplexBuffer is incomplete.
class HEPH_API ComplexBuffer final :
		public BufferBase<ComplexBuffer, std::complex<double>>,
		public BufferArithmeticOperators<ComplexBuffer, std::complex<double>, double>,
		public BufferArithmeticOperators<ComplexBuffer, std::complex<double>>,
		public BufferArithmeticOperators<ComplexBuffer, std::complex<double>, ComplexBuffer,
				std::complex<double>>,
		public BufferArithmeticOperators<ComplexBuffer, std::complex<double>, DoubleBuffer, double>,
		public BufferUnaryMinusOperator<ComplexBuffer, std::complex<double>> {
public:
	/** @copydoc BufferBase::BufferBase() */
	ComplexBuffer();

	/** @copydoc BufferBase::BufferBase(size_t) */
	explicit ComplexBuffer(size_t size);

	/** @copydoc BufferBase::BufferBase(size_t,BufferFlags) */
	ComplexBuffer(size_t size, BufferFlags flags);

	/** @copydoc BufferBase::BufferBase(const std::initializer_list<Tdata>& rhs) */
	ComplexBuffer(const std::initializer_list<double>& rhs);

	/** @copydoc BufferBase::BufferBase(const std::initializer_list<Tdata>& rhs) */
	ComplexBuffer(const std::initializer_list<std::complex<double>>& rhs);

	/** @copydoc BufferBase::BufferBase(const BufferBase& rhs) */
	explicit ComplexBuffer(const DoubleBuffer& rhs);

	/** @copydoc BufferBase::BufferBase(const BufferBase& rhs) */
	ComplexBuffer(const ComplexBuffer& rhs);

	/** @copydoc BufferBase::BufferBase(BufferBase&& rhs) */
	ComplexBuffer(ComplexBuffer&& rhs) noexcept;

	ComplexBuffer& operator=(const std::initializer_list<double>& rhs);
	ComplexBuffer& operator=(const std::initializer_list<std::complex<double>>& rhs);
	ComplexBuffer& operator=(const DoubleBuffer& rhs);
	ComplexBuffer& operator=(const ComplexBuffer& rhs);
	ComplexBuffer& operator=(ComplexBuffer&& rhs) noexcept;

	/** @copydoc SignedArithmeticBuffer::Invert */
	void Invert();

private:
	static void AddEventHandlers();
	static void ResultCreatedEventHandler(const Heph::EventParams& params);
	static void ResultCreatedEventHandlerDouble(const Heph::EventParams& params);
	static void ResultCreatedEventHandlerComplexBuffer(const Heph::EventParams& params);
	static void ResultCreatedEventHandlerDoubleBuffer(const Heph::EventParams& params);
};
};

#endif
