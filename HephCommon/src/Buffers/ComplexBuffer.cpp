#include "Buffers/ComplexBuffer.h"
#include "HephMath.h"
#include <memory>

namespace Heph {
ComplexBuffer::ComplexBuffer() : BufferBase<ComplexBuffer, std::complex<double>>() {
	ComplexBuffer::AddEventHandlers();
}
ComplexBuffer::ComplexBuffer(size_t size) : BufferBase<ComplexBuffer, std::complex<double>>(size) {
	ComplexBuffer::AddEventHandlers();
}
ComplexBuffer::ComplexBuffer(size_t size, BufferFlags flags)
		: BufferBase<ComplexBuffer, std::complex<double>>(size, flags) {
	ComplexBuffer::AddEventHandlers();
}

ComplexBuffer::ComplexBuffer(const std::initializer_list<double>& rhs)
		: BufferBase<ComplexBuffer, std::complex<double>>(
				  rhs.size(), BufferFlags::AllocUninitialized) {
	ComplexBuffer::AddEventHandlers();

	for (size_t i = 0; i < this->size; ++i) {
		(*this)[i] = rhs.begin()[i];
	}
}

ComplexBuffer::ComplexBuffer(const std::initializer_list<std::complex<double>>& rhs)
		: BufferBase<ComplexBuffer, std::complex<double>>(rhs) {
	ComplexBuffer::AddEventHandlers();
}

ComplexBuffer::ComplexBuffer(const DoubleBuffer& rhs)
		: BufferBase<ComplexBuffer, std::complex<double>>(
				  rhs.Size(), BufferFlags::AllocUninitialized) {
	ComplexBuffer::AddEventHandlers();

	for (size_t i = 0; i < this->size; ++i) {
		(*this)[i] = rhs[i];
	}
}

ComplexBuffer::ComplexBuffer(const ComplexBuffer& rhs)
		: BufferBase<ComplexBuffer, std::complex<double>>(rhs) {
	ComplexBuffer::AddEventHandlers();
}

ComplexBuffer::ComplexBuffer(ComplexBuffer&& rhs) noexcept
		: BufferBase<ComplexBuffer, std::complex<double>>(std::move(rhs)) {
	ComplexBuffer::AddEventHandlers();
}

ComplexBuffer& ComplexBuffer::operator=(const std::initializer_list<double>& rhs) {
	this->Release();

	this->size = rhs.size();
	if (this->size > 0) {
		this->pData = ComplexBuffer::AllocateUninitialized(this->SizeAsByte());
		for (size_t i = 0; i < this->size; ++i) {
			(*this)[i] = rhs.begin()[i];
		}
	}

	return *this;
}

ComplexBuffer& ComplexBuffer::operator=(const std::initializer_list<std::complex<double>>& rhs) {
	return BufferBase::operator=(rhs);
}

ComplexBuffer& ComplexBuffer::operator=(const DoubleBuffer& rhs) {
	this->Release();

	this->size = rhs.Size();
	if (this->size > 0) {
		const size_t size_byte = this->SizeAsByte();
		this->pData = ComplexBuffer::AllocateUninitialized(size_byte);
		for (size_t i = 0; i < this->size; ++i) {
			(*this)[i] = rhs[i];
		}
	}

	return *this;
}

ComplexBuffer& ComplexBuffer::operator=(const ComplexBuffer& rhs) {
	return BufferBase::operator=(rhs);
}

ComplexBuffer& ComplexBuffer::operator=(ComplexBuffer&& rhs) noexcept {
	return BufferBase::operator=(std::move(rhs));
}

void ComplexBuffer::Invert() {
	for (size_t i = 0; i < this->size; ++i) {
		this->pData[i] = -this->pData[i];
	}
}

void ComplexBuffer::AddEventHandlers() {
	if (!BufferOperatorEvents<ComplexBuffer, std::complex<double>>::OnResultCreated
					.EventHandlerExists(ComplexBuffer::ResultCreatedEventHandler)) {
		BufferOperatorEvents<ComplexBuffer, std::complex<double>>::OnResultCreated +=
				ComplexBuffer::ResultCreatedEventHandler;
		BufferOperatorEvents<ComplexBuffer, DoubleBuffer>::OnResultCreated +=
				ComplexBuffer::ResultCreatedEventHandlerDouble;
		BufferOperatorEvents<ComplexBuffer, ComplexBuffer>::OnResultCreated +=
				ComplexBuffer::ResultCreatedEventHandlerComplexBuffer;
		BufferOperatorEvents<ComplexBuffer, DoubleBuffer>::OnResultCreated +=
				ComplexBuffer::ResultCreatedEventHandlerDoubleBuffer;
	}
}

void ComplexBuffer::ResultCreatedEventHandler(const EventParams& params) {
	BufferOperatorResultCreatedEventArgs<ComplexBuffer, std::complex<double>>* pArgs =
			(BufferOperatorResultCreatedEventArgs<ComplexBuffer, std::complex<double>>*)
					params.pArgs;

	pArgs->result.pData = ComplexBuffer::AllocateUninitialized(pArgs->lhs.SizeAsByte());
	pArgs->result.size = pArgs->lhs.size;
}

void ComplexBuffer::ResultCreatedEventHandlerDouble(const EventParams& params) {
	BufferOperatorResultCreatedEventArgs<ComplexBuffer, double>* pArgs =
			(BufferOperatorResultCreatedEventArgs<ComplexBuffer, double>*)params.pArgs;

	pArgs->result.pData = ComplexBuffer::AllocateUninitialized(pArgs->lhs.SizeAsByte());
	pArgs->result.size = pArgs->lhs.size;
}

void ComplexBuffer::ResultCreatedEventHandlerComplexBuffer(const EventParams& params) {
	BufferOperatorResultCreatedEventArgs<ComplexBuffer, ComplexBuffer>* pArgs =
			(BufferOperatorResultCreatedEventArgs<ComplexBuffer, ComplexBuffer>*)params.pArgs;

	pArgs->result.pData = ComplexBuffer::AllocateUninitialized(pArgs->lhs.SizeAsByte());
	pArgs->result.size = pArgs->lhs.size;
}

void ComplexBuffer::ResultCreatedEventHandlerDoubleBuffer(const EventParams& params) {
	BufferOperatorResultCreatedEventArgs<ComplexBuffer, DoubleBuffer>* pArgs =
			(BufferOperatorResultCreatedEventArgs<ComplexBuffer, DoubleBuffer>*)params.pArgs;

	pArgs->result.pData = ComplexBuffer::AllocateUninitialized(pArgs->lhs.SizeAsByte());
	pArgs->result.size = pArgs->lhs.size;
}

// Explicit instantiation for building shared libraries.
template class HEPH_API BufferBase<ComplexBuffer, std::complex<double>>;

template class HEPH_API BufferAdditionOperator<ComplexBuffer, std::complex<double>>;
template class HEPH_API BufferSubtractionOperator<ComplexBuffer, std::complex<double>>;
template class HEPH_API BufferDivisionOperator<ComplexBuffer, std::complex<double>>;
template class HEPH_API BufferMultiplicationOperator<ComplexBuffer, std::complex<double>>;
template class HEPH_API BufferArithmeticOperators<ComplexBuffer, std::complex<double>>;
template struct HEPH_API BufferOperatorResultCreatedEventArgs<ComplexBuffer, std::complex<double>>;
template struct HEPH_API BufferOperatorEvents<ComplexBuffer, std::complex<double>>;

template class HEPH_API BufferAdditionOperator<ComplexBuffer, std::complex<double>, double>;
template class HEPH_API BufferSubtractionOperator<ComplexBuffer, std::complex<double>, double>;
template class HEPH_API BufferDivisionOperator<ComplexBuffer, std::complex<double>, double>;
template class HEPH_API BufferMultiplicationOperator<ComplexBuffer, std::complex<double>, double>;
template class HEPH_API BufferArithmeticOperators<ComplexBuffer, std::complex<double>, double>;
template struct HEPH_API BufferOperatorResultCreatedEventArgs<ComplexBuffer, double>;
template struct HEPH_API BufferOperatorEvents<ComplexBuffer, double>;

template class HEPH_API BufferAdditionOperator<ComplexBuffer, std::complex<double>, ComplexBuffer,
		std::complex<double>>;
template class HEPH_API BufferSubtractionOperator<ComplexBuffer, std::complex<double>,
		ComplexBuffer, std::complex<double>>;
template class HEPH_API BufferDivisionOperator<ComplexBuffer, std::complex<double>, ComplexBuffer,
		std::complex<double>>;
template class HEPH_API BufferMultiplicationOperator<ComplexBuffer, std::complex<double>,
		ComplexBuffer, std::complex<double>>;
template class HEPH_API BufferArithmeticOperators<ComplexBuffer, std::complex<double>,
		ComplexBuffer, std::complex<double>>;
template struct HEPH_API BufferOperatorResultCreatedEventArgs<ComplexBuffer, ComplexBuffer>;
template struct HEPH_API BufferOperatorEvents<ComplexBuffer, ComplexBuffer>;

template class HEPH_API
		BufferAdditionOperator<ComplexBuffer, std::complex<double>, DoubleBuffer, double>;
template class HEPH_API
		BufferSubtractionOperator<ComplexBuffer, std::complex<double>, DoubleBuffer, double>;
template class HEPH_API
		BufferDivisionOperator<ComplexBuffer, std::complex<double>, DoubleBuffer, double>;
template class HEPH_API
		BufferMultiplicationOperator<ComplexBuffer, std::complex<double>, DoubleBuffer, double>;
template class HEPH_API
		BufferArithmeticOperators<ComplexBuffer, std::complex<double>, DoubleBuffer, double>;
template struct HEPH_API BufferOperatorResultCreatedEventArgs<ComplexBuffer, DoubleBuffer>;
template struct HEPH_API BufferOperatorEvents<ComplexBuffer, DoubleBuffer>;

template class HEPH_API BufferUnaryMinusOperator<ComplexBuffer, std::complex<double>>;
}
