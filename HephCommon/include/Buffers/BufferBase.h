#ifndef HEPHCOMMON_BUFFERS_BUFFERBASE_H
#define HEPHCOMMON_BUFFERS_BUFFERBASE_H
#include "HephAudioShared.h"
#include "Exceptions/InsufficientMemoryException.h"
#include "Exceptions/InvalidArgumentException.h"
#include <algorithm>
#include <cstring>
#include <memory>
#include <new>
#include <type_traits>
#include <vector>

/** @file */

namespace Heph {
enum BufferFlags {
	None = 0,
	/**
	 * @brief Do not initialize the elements after allocating memory.<br>
	 * Used in constructors.
	 *
	 */
	AllocUninitialized = 1
};

/**
 * @brief Allocator for the buffers.
 *
 * @tparam T Type of the elements.
 */
template<typename T>
class BufferAllocator : public std::allocator<T> {
public:
	template<typename U>
	struct rebind {
		using other = BufferAllocator<U>;
	};

public:
	/** @copydoc default_constructor */
	BufferAllocator() = default;

	/** @copydoc copy_constructor */
	template<typename U>
	BufferAllocator(const BufferAllocator<U>& rhs) noexcept : std::allocator<T>(rhs) {}

	T* allocate(size_t n) {
		try {
			return std::allocator<T>::allocate(n);
		} catch (const std::bad_alloc&) {
			HEPH_RAISE_AND_THROW_EXCEPTION(
					nullptr, InsufficientMemoryException(HEPH_FUNC, "Insufficient memory"));
		}
	}

	template<typename U>
	void construct(U* p) noexcept(std::is_nothrow_default_constructible<U>::value) {
		::new ((void*)p) U;
	}

	template<typename U, typename... Args>
	void construct(U* p, Args&&... args) {
		::new ((void*)p) U(std::forward<Args>(args)...);
	}
};

/**
 * @brief Base class for buffers. Provides basic buffer operations and methods.
 *
 * @tparam Tself Type of the final buffer that inherits from this class (CRTP).
 * @tparam Tdata Type of the data the buffer stores.
 */
template<class Tself, typename Tdata>
class HEPH_API BufferBase {
	static_assert(
			std::is_default_constructible<Tdata>::value, "Tdata must have a default constructor");
	static_assert(
			std::is_trivially_destructible<Tdata>::value, "Tdata must be trivially destructible");

protected:
	/**
	 * Elements of the buffer.
	 *
	 */
	std::vector<Tdata, BufferAllocator<Tdata>> data;

protected:
	/** @copydoc default_constructor */
	BufferBase() : data() {}

	/**
	 * @copydoc constructor
	 *
	 * @param size Number of elements the buffer will store.
	 */
	explicit BufferBase(size_t size) : data(size, Tdata()) {}

	/**
	 * @copydoc constructor
	 *
	 * @param size Number of elements the buffer will store.
	 * @param flags Flags.
	 */
	BufferBase(size_t size, BufferFlags flags) : data() {
		if (flags & BufferFlags::AllocUninitialized)
			this->data.resize(size);
		else
			this->data.resize(size, Tdata());
	}

	/**
	 * @copydoc constructor
	 *
	 * @param rhs A list of elements the buffer will store.
	 */
	BufferBase(const std::initializer_list<Tdata>& rhs) : data(rhs) {}

	/** @copydoc copy_constructor */
	BufferBase(const BufferBase& rhs) : data(rhs.data) {}

	/** @copydoc move_constructor */
	BufferBase(BufferBase&& rhs) noexcept : data(std::move(rhs.data)) {}

	Tself& operator=(const std::initializer_list<Tdata>& rhs) {
		this->Release();
		this->data = rhs;
		return *(Tself*)this;
	}

	Tself& operator=(const Tself& rhs) {
		if (this != &rhs) {
			this->Release();
			this->data = rhs.data;
		}
		return *(Tself*)this;
	}

	Tself& operator=(Tself&& rhs) noexcept {
		if (this != &rhs) {
			this->Release();
			this->data = std::move(rhs.data);
			rhs.data.clear();
		}
		return *(Tself*)this;
	}

public:
	/** @copydoc destructor */
	virtual ~BufferBase() = default;

	/**
	 * Creates a copy of the current buffer that is shifted to the left.
	 *
	 * @param rhs Number of elements to shift.
	 *
	 */
	virtual Tself operator<<(size_t rhs) const {
		const size_t size = this->data.size();

		Tself result{};
		if (rhs < size) {
			result.data.reserve(size);
			result.data.assign(this->data.begin() + rhs, this->data.end());
		}
		result.data.resize(size, Tdata());

		return result;
	}

	/**
	 * Shifts the current buffer to the left.
	 *
	 * @param rhs Number of elements to shift.
	 */
	virtual Tself& operator<<=(size_t rhs) {
		if (rhs >= this->data.size()) {
			this->Reset();
		} else if (rhs > 0) {
			std::copy(this->data.begin() + rhs, this->data.end(), this->data.begin());
			std::fill(this->data.end() - rhs, this->data.end(), Tdata());
		}

		return *(Tself*)this;
	}

	/**
	 * Creates a copy of the current buffer that is shifted to the right.
	 *
	 * @param rhs Number of elements to shift.
	 *
	 */
	virtual Tself operator>>(size_t rhs) const {
		const size_t size = this->data.size();

		Tself result{};
		if (rhs < size) {
			result.data.reserve(size);
			result.data.resize(rhs, Tdata());
			result.data.insert(result.data.end(), this->data.begin(), this->data.end() - rhs);
		} else {
			result.data.resize(size, Tdata());
		}

		return result;
	}

	/**
	 * Shifts the current buffer to the right.
	 *
	 * @param rhs Number of elements to shift.
	 */
	virtual Tself& operator>>=(size_t rhs) {
		if (rhs >= this->data.size()) {
			this->Reset();
		} else if (rhs > 0) {
			std::copy_backward(this->data.begin(), this->data.end() - rhs, this->data.end());
			std::fill(this->data.begin(), this->data.begin() + rhs, Tdata());
		}
		return *(Tself*)this;
	}

	virtual bool operator==(const Tself& rhs) const {
		return this->data == rhs.data;
	}

	virtual bool operator!=(const Tself& rhs) const {
		return !((*this) == rhs);
	}

	/**
	 * Gets the element at the provided index.
	 * @note This method does not check if the index is valid, use \link Heph::BufferBase::At At
	 * \endlink method for error checking.
	 *
	 */
	Tdata& operator[](size_t index) const {
		return const_cast<Tdata&>(this->data[index]);
	}

	/**
	 * Gets the number of elements stored.
	 *
	 */
	size_t Size() const {
		return this->data.size();
	}

	/**
	 * Gets the size of the buffer in bytes.
	 *
	 */
	size_t SizeAsByte() const {
		return this->data.size() * sizeof(Tdata);
	}

	/**
	 * Gets the element at the provided index.
	 *
	 */
	Tdata& At(size_t index) const {
		if (index >= this->data.size()) {
			HEPH_RAISE_AND_THROW_EXCEPTION(
					this, InvalidArgumentException(HEPH_FUNC, "Index out of bounds"));
		}
		return const_cast<Tdata&>(this->data[index]);
	}

	/**
	 * Checks whether the buffer is empty.
	 *
	 * @return True if the buffer is empty, otherwise false.
	 */
	virtual bool IsEmpty() const {
		return this->data.empty();
	}

	/**
	 * Sets all elements to their default value.
	 *
	 */
	virtual void Reset() {
		std::fill(this->data.begin(), this->data.end(), Tdata());
	}

	/**
	 * Releases the resources.
	 *
	 */
	virtual void Release() {
		this->data.clear();
		this->data.shrink_to_fit();
	}

	/**
	 * Gets the desired part of the buffer as a new instance.
	 *
	 * @param index Index of the first element of the sub buffer.
	 * @param size Number of elements the sub buffer will store.
	 *
	 */
	virtual Tself SubBuffer(size_t index, size_t size) const {
		Tself result{};

		if (size > 0) {
			if (index >= this->data.size()) {
				HEPH_RAISE_AND_THROW_EXCEPTION(
						this, InvalidArgumentException(HEPH_FUNC, "Index out of bounds"));
			}

			const size_t copySize = std::min(size, this->data.size() - index);
			result.data.reserve(size);
			result.data.assign(this->data.begin() + index, this->data.begin() + index + copySize);
			result.data.resize(size, Tdata());
		}

		return result;
	}

	/**
	 * Adds the elements of the \a rhs to the start of the current buffer.
	 *
	 * @param rhs The buffer whose elements will be added.
	 *
	 */
	virtual void Prepend(const Tself& rhs) {
		BufferBase::Insert(rhs, 0);
	}

	/**
	 * Adds the elements of the \a rhs to the end of the current buffer.
	 *
	 * @param rhs The buffer whose elements will be added.
	 *
	 */
	virtual void Append(const Tself& rhs) {
		BufferBase::Insert(rhs, this->data.size());
	}

	/**
	 * Adds the elements of the \a rhs to the provided position of the current buffer.
	 *
	 * @param rhs The buffer whose elements will be added.
	 *
	 */
	virtual void Insert(const Tself& rhs, size_t index) {
		if (rhs.data.empty()) {
			return;
		}
		if (index > this->data.size()) {
			HEPH_RAISE_AND_THROW_EXCEPTION(
					this, InvalidArgumentException(HEPH_FUNC, "Index out of bounds"));
		}

		if (&rhs.data == &this->data) {
			const std::vector<Tdata, BufferAllocator<Tdata>> rhsData = rhs.data;
			this->data.insert(this->data.begin() + index, rhsData.begin(), rhsData.end());
		} else {
			this->data.insert(this->data.begin() + index, rhs.data.begin(), rhs.data.end());
		}
	}

	/**
	 * Removes the desired portion of the buffer.
	 *
	 * @param index Index of the first element that will be removed.
	 * @param size Number of elements to remove.
	 *
	 */
	virtual void Cut(size_t index, size_t size) {
		if (this->data.empty() || size == 0) {
			return;
		}
		if (index >= this->data.size()) {
			HEPH_RAISE_AND_THROW_EXCEPTION(
					this, InvalidArgumentException(HEPH_FUNC, "Index out of bounds"));
		}

		const size_t cutSize = std::min(size, this->data.size() - index);
		this->data.erase(this->data.begin() + index, this->data.begin() + index + cutSize);
	}

	/**
	 * Replaces the desired portion of the buffer with the contents of the \a rhs.
	 *
	 * @param rhs The buffer whose elements will be used to replace the current buffer's elements.
	 * @param index Index of the first element that will be replaced.
	 *
	 */
	virtual void Replace(const Tself& rhs, size_t index) {
		this->Replace(rhs, index, rhs.data.size());
	}

	/**
	 * Replaces the desired portion of the buffer with the contents of the \a rhs.
	 *
	 * @param rhs The buffer whose elements will be used to replace the current buffer's elements.
	 * @param index Index of the first element that will be replaced.
	 * @param size Number of elements to replace.
	 *
	 */
	virtual void Replace(const Tself& rhs, size_t index, size_t size) {
		if (size > rhs.data.size()) {
			HEPH_RAISE_AND_THROW_EXCEPTION(this,
					InvalidArgumentException(
							HEPH_FUNC, "size cannot be greater than the rhs buffer size"))
		}
		if (this->data.empty() || size == 0) {
			return;
		}
		if (index >= this->data.size()) {
			HEPH_RAISE_AND_THROW_EXCEPTION(
					this, InvalidArgumentException(HEPH_FUNC, "Index out of bounds"));
		}

		size = std::min(size, this->data.size() - index);
		if (&rhs.data == &this->data) {
			const std::vector<Tdata, BufferAllocator<Tdata>> rhsData = rhs.data;
			std::copy(rhsData.begin(), rhsData.begin() + size, this->data.begin() + index);
		} else {
			std::copy(rhs.data.begin(), rhs.data.begin() + size, this->data.begin() + index);
		}
	}

	/**
	 * Changes the size of the buffer.<br>
	 * If new size is less than the old, excess elements from the end will be removed.
	 *
	 */
	virtual void Resize(size_t newSize) {
		if (this->data.size() != newSize) {
			if (newSize == 0) {
				this->Release();
			} else {
				this->data.resize(newSize, Tdata());
			}
		}
	}

	/**
	 * Reverses the buffer (first element to last and vice versa).
	 *
	 */
	virtual void Reverse() {
		std::reverse(this->data.begin(), this->data.end());
	}

	/**
	 * Gets the pointer to the first element if buffer is not empty, otherwise nullptr.
	 *
	 */
	Tdata* begin() const {
		return const_cast<Tdata*>(this->data.data());
	}

	/**
	 * Gets the pointer to the end of the buffer (not the last element!) if buffer is not empty,
	 * otherwise nullptr.
	 *
	 */
	Tdata* end() const {
		return this->begin() + this->data.size();
	}
};
}

#endif
