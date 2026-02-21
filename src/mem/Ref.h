#ifndef D_PVL_MEM_REF_H
#define D_PVL_MEM_REF_H

namespace pvl {
namespace mem {

template<class T>
class Ref
{
public:
	/* NOLINTBEGIN(*-explicit-*) */
	Ref(T& t) : mRef(t) {}

	operator T&() { return *mRef; }
	operator const T&() const { return *mRef; }

	T& get() { return *mRef; }
	const T& get() const { return *mRef; }
	/* NOLINTEND(*-explicit-*) */

	/* NOLINTBEGIN(google-runtime-operator) */
	T* operator&() { return mRef; }
	const T* operator&() const { return mRef; }
	/* NOLINTEND(google-runtime-operator) */

private:
	T* mRef;
};

template<class T>
class CRef
{
public:
	/* NOLINTBEGIN(*-explicit-*) */
	CRef(const T& t) : mRef(t) {}
	CRef(const Ref<T>& r) : mRef(r.mRef) {}

	operator const T&() const { return *mRef; }
	const T& get() const { return *mRef; }
	/* NOLINTEND(*-explicit-*) */

	/* NOLINTBEGIN(google-runtime-operator) */
	const T* operator&() const { return mRef; }
	/* NOLINTEND(google-runtime-operator) */

private:
	const T* mRef;
};

} /*namespace mem*/
} /*namespace pvl*/

#endif
