#ifndef D_PVL_LANG_ERRCHECK_H
#define D_PVL_LANG_ERRCHECK_H

#include <cstddef>
#include <type_traits>
#include <utility>

namespace pvl {
namespace lang {

template<typename T, typename E>
class ErrCheck
{
private:
	template<typename S>
	using value_t = std::conditional_t<std::is_lvalue_reference<S>::value,
		std::reference_wrapper<std::remove_reference_t<S>>,
		std::remove_reference_t<S>>;

public:
	explicit ErrCheck(T val) : mErr(false) { new (&mVal.t) value_t<T>(std::forward<T>(val)); }
	explicit ErrCheck(E err) : mErr(true) { new (&mVal.e) value_t<E>(std::forward<E>(err)); }

	~ErrCheck()
	{
		if (mErr) {
			mVal.e.~value_t<E>();
		} else {
			mVal.t.~value_t<T>();
		}
	}

	ErrCheck(const ErrCheck& other) : mErr(other.mErr)
	{
		if (mErr) {
			new (&mVal.e) value_t<E>(other.mVal.e);
		} else {
			new (&mVal.t) value_t<T>(other.mVal.t);
		}
	}

	ErrCheck(ErrCheck&& other) noexcept : mErr(other.mErr)
	{
		if (mErr) {
			new (&mVal.e) value_t<E>(std::move(other.mVal.e));
		} else {
			new (&mVal.t) value_t<T>(std::move(other.mVal.t));
		}
	}

	ErrCheck& operator=(const ErrCheck& other)
	{
		if (this == &other) {
			return *this;
		}
		mErr = other.mErr;
		if (mErr) {
			mVal.e = other.mVal.e;
		} else {
			mVal.t = other.mVal.t;
		}
	}

	ErrCheck& operator=(ErrCheck&& other) noexcept
	{
		if (this == &other) {
			return *this;
		}
		mErr = other.mErr;
		if (mErr) {
			mVal.e = std::move(other.mVal.e);
		} else {
			mVal.t = std::move(other.mVal.t);
		}
	}

	template<typename CalledIfOk, typename CalledOnErr>
	void ifOkElse(const CalledIfOk& callbackOk, const CalledOnErr& callbackErr)
	{
		if (mErr) {
			callbackErr(mVal.e);
		} else {
			callbackOk(mVal.t);
		}
	}

	template<typename CalledIfOk, typename CalledOnErr>
	void ifOkElse(const CalledIfOk& callbackOk, const CalledOnErr& callbackErr) const
	{
		if (mErr) {
			callbackErr(mVal.e);
		} else {
			callbackOk(mVal.t);
		}
	}

	template<typename CalledIfOk>
	void ifOk(const CalledIfOk& callbackOk)
	{
		if (!mErr) {
			callbackOk(mVal.t);
		}
	}

	template<typename CalledIfOk>
	void ifOk(const CalledIfOk& callbackOk) const
	{
		if (!mErr) {
			callbackOk(mVal.t);
		}
	}

	template<typename CalledOnErr, typename CalledIfOk>
	void ifErrElse(const CalledOnErr& callbackErr, const CalledIfOk& callbackOk)
	{
		ifOkElse(callbackOk, callbackErr);
	}

	template<typename CalledOnErr, typename CalledIfOk>
	void ifErrElse(const CalledOnErr& callbackErr, const CalledIfOk& callbackOk) const
	{
		ifOkElse(callbackOk, callbackErr);
	}

	template<typename CalledOnErr>
	void ifErr(const CalledOnErr& callbackErr)
	{
		if (mErr) {
			callbackErr(mVal.e);
		}
	}

	template<typename CalledOnErr>
	void ifErr(const CalledOnErr& callbackErr) const
	{
		if (mErr) {
			callbackErr(mVal.e);
		}
	}

private:
	union TE
	{
		std::nullptr_t null;
		value_t<T> t;
		value_t<E> e;

		TE() : null(nullptr) {}
	};

	TE mVal;
	bool mErr;
};

} /*namespace lang*/
} /*namespace pvl*/

#endif
