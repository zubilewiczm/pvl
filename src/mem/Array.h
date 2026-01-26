#ifndef D_PVL_MEM_ARRAY_H
#define D_PVL_MEM_ARRAY_H

#include <cstddef>
#include <initializer_list>
#include <memory>

#include "../lang/ErrCheck.h"

namespace pvl {
namespace mem {

template<typename T>
class Array
{
public:
	struct OutOfBounds
	{
		std::size_t idx;
	};

	using SafeRef = lang::ErrCheck<T&, OutOfBounds>;
	using SafeConstRef = lang::ErrCheck<const T&, OutOfBounds>;

public:
	explicit Array(std::size_t size);
	Array(std::initializer_list<T> list);
	~Array() = default;

	Array(const Array& other);
	Array(Array&& other) noexcept;
	Array& operator=(const Array& other);
	Array& operator=(Array&& other) noexcept;

	T& operator[](const std::size_t idx) { return mBuffer[idx]; }
	const T& operator[](const std::size_t idx) const { return mBuffer[idx]; }

	SafeRef at(std::size_t idx);
	SafeConstRef at(std::size_t idx) const;

	std::size_t size() const { return mSize; }
	bool isInBounds(const std::size_t idx) const { return idx < mSize; }

	T* begin() { return &mBuffer[0]; }
	T* end() { return begin() + mSize; }
	const T* begin() const { return &mBuffer[0]; }
	const T* end() const { return begin() + mSize; }
	const T* cbegin() const { return begin(); }
	const T* cend() const { return end(); }

private:
	std::unique_ptr<T[]> mBuffer;
	std::size_t mSize;
};

} /*namespace mem*/
} /*namespace pvl*/

#include "Array.tpp"

#endif
