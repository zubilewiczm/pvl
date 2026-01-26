#ifndef D_PVL_MEM_ARRAY_TPP
#define D_PVL_MEM_ARRAY_TPP

#ifndef D_PVL_MEM_ARRAY_H
#error "a TPP is not included from the corresponding header file"
#include "Array.h"
#endif

#include <cstring>
#include <memory>
#include <utility>

namespace pvl {
namespace mem {

template<typename T>
Array<T>::Array(std::size_t size)
	: mSize(size)
{
	if (size > 0) {
		mBuffer.reset(new T[size]);
	}
}

template<typename T>
Array<T>::Array(std::initializer_list<T> list)
	: mSize(list.size())
{
	if (list.size() == 0) {
		return;
	}
	mBuffer.reset(new T[list.size()]);
	std::size_t i = 0;
	for (const T& elem : list) {
		mBuffer[i++] = elem;
	}
}

template<typename T>
Array<T>::Array(const Array& other)
	: mBuffer(new T[other.mSize]), mSize(other.mSize)
{
	std::memcpy(mBuffer.get(), other.mBuffer.get(), mSize);
}

template<typename T>
Array<T>::Array(Array&& other) noexcept
	: mBuffer(std::move(other.mBuffer)), mSize(std::exchange(other.mSize, 0))
{
}

template<typename T>
Array<T>& Array<T>::operator=(const Array& other)
{
	if (this == &other) {
		return *this;
	}
	mSize = other.mSize;
	mBuffer = std::unique_ptr<T[]>(new T[mSize]);
	std::memcpy(mBuffer.get(), other.mBuffer.get(), mSize);
	return *this;
}

template<typename T>
Array<T>& Array<T>::operator=(Array&& other) noexcept
{
	mBuffer = std::move(other.mBuffer);
	mSize = std::exchange(other.mSize, 0);
	return *this;
}

template<typename T>
typename Array<T>::SafeRef Array<T>::at(const std::size_t idx)
{
	if (!isInBounds(idx)) {
		return SafeRef(OutOfBounds{idx});
	}
	return SafeRef(mBuffer[idx]);
}

template<typename T>
typename Array<T>::SafeConstRef Array<T>::at(const std::size_t idx) const
{
	if (!isInBounds(idx)) {
		return SafeConstRef(OutOfBounds{idx});
	}
	return SafeConstRef(mBuffer[idx]);
}

} /*namespace mem*/
} /*namespace pvl*/

#endif
