#ifndef D_PVL_MEM_ARRAY_H
#define D_PVL_MEM_ARRAY_H

#include <cstddef>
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

	using iterator = T*;
	using const_iterator = const T*;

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

	iterator begin() { return &mBuffer[0]; }
	iterator end() { return begin() + mSize; }
	const_iterator begin() const { return &mBuffer[0]; }
	const_iterator end() const { return begin() + mSize; }
	const_iterator cbegin() const { return begin(); }
	const_iterator cend() const { return end(); }

private:
	std::unique_ptr<T[]> mBuffer;
	std::size_t mSize;
};

} /*namespace mem*/
} /*namespace pvl*/

#include "Array.tpp"

#endif
