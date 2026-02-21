#ifndef D_PVL_MEM_EARRAY_H
#define D_PVL_MEM_EARRAY_H

#include <utility>
#include <vector>

#include "../lang/ErrCheck.h"

namespace pvl {
namespace mem {

template<typename T>
class EArray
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
	EArray() = default;
	EArray(std::initializer_list<T> list);

	T& operator[](const std::size_t idx) { return mBuffer[idx]; }
	const T& operator[](const std::size_t idx) const { return mBuffer[idx]; }

	SafeRef at(std::size_t idx);
	SafeConstRef at(std::size_t idx) const;

	void append(T elem) { mBuffer.emplace_back(std::move(elem)); }

	std::size_t size() const { return mBuffer.size(); }
	bool isInBounds(const std::size_t idx) const { return idx < size(); }

	iterator begin() { return mBuffer.begin(); }
	iterator end() { return mBuffer.end(); }
	const_iterator begin() const { return mBuffer.begin(); }
	const_iterator end() const { return mBuffer.end(); }
	const_iterator cbegin() const { return mBuffer.cbegin(); }
	const_iterator cend() const { return mBuffer.cend(); }

private:
	std::vector<T> mBuffer;
};

template<typename T>
typename EArray<T>::SafeRef EArray<T>::at(const std::size_t idx)
{
	if (!isInBounds(idx)) {
		return SafeRef(OutOfBounds{idx});
	}
	return SafeRef(mBuffer[idx]);
}

template<typename T>
typename EArray<T>::SafeConstRef EArray<T>::at(const std::size_t idx) const
{
	if (!isInBounds(idx)) {
		return SafeConstRef(OutOfBounds{idx});
	}
	return SafeConstRef(mBuffer[idx]);
}

} /*namespace mem*/
} /*namespace pvl*/

#endif
