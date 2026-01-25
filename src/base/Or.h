#ifndef DEF_BASE_OR_H
#define DEF_BASE_OR_H

#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>

namespace base {
namespace detail {

template<typename... Ts>
union VariadicUnion;

template<>
union VariadicUnion<>
{
};

template<typename T1, typename... Ts>
union VariadicUnion<T1, Ts...>
{
	T1 mValue;
	VariadicUnion<Ts...> mRest;
};

template<typename V, std::size_t I, typename T, typename... Ts, std::enable_if_t<(I == 0), bool> = true>
constexpr VariadicUnion<T, Ts...> make_union(V&& v)
{
	VariadicUnion<T, Ts...> u{};
	u.mValue = std::forward<V>(v);
	return u;
}

template<typename V, std::size_t I, typename T, typename... Ts, std::enable_if_t<(I > 0), bool> = true>
constexpr VariadicUnion<T, Ts...> make_union(V&& v)
{
	VariadicUnion<T, Ts...> u{};
	u.mRest = make_union<V, I - 1, Ts...>(std::forward<V>(v));
	return u;
}

template<typename V, std::size_t I>
constexpr VariadicUnion<> make_union(V&& v)
{
	static_assert(false, "Cannot assign to an empty union");
	return VariadicUnion<>{};
}

template<typename... Fs>
struct Cases
{
};

template<typename F>
struct Cases<F> : private F
{
	Cases(F f) : F(std::move(f)) {}
	using F::operator();
};

template<typename F, typename... Fs>
struct Cases<F, Fs...> : private F, private Cases<Fs...>
{
	Cases(F f, Fs... fs) : F(std::move(f)), Cases<Fs...>(std::move(fs)...) {}
	using F::operator();
	using Cases<Fs...>::operator();
};

template<typename R, typename F>
constexpr auto apply_to_union(F&& /*f*/, std::size_t /*i*/, const VariadicUnion<>& /*u*/)
{
	return R();
}

template<typename R, typename F, typename... Ts, std::enable_if_t<(sizeof...(Ts) > 0), bool> = true>
constexpr auto apply_to_union(F&& f, std::size_t i, const VariadicUnion<Ts...>& u)
{
	if (i > 0) {
		return apply_to_union<R>(std::forward<F>(f), i - 1, u.mRest);
	}
	return R(f(u.mValue));
}

} /*namespace detail*/

template<typename... Ts>
class Or
{
	template<std::size_t I>
	using T = std::tuple_element_t<I, std::tuple<Ts...>>;

public:
	template<typename S>
	constexpr Or(S&& arg)
	{
	}

	template<std::size_t I>
	static constexpr Or intro(T<I - 1> init)
	{
		static_assert(I > 0, "intro accepts only strictly positive indexes");
		return Or(I - 1, detail::make_union<T<I - 1>, I - 1, Ts...>(std::move(init)));
	}

	template<typename R, typename... FTs>
	constexpr R elim(FTs&&... fts)
	{
		using namespace detail;
		return apply_to_union<R>(Cases<FTs...>(std::forward<FTs>(fts)...), mTag, mVariants);
	}

private:
	constexpr Or(std::size_t i, const detail::VariadicUnion<Ts...>& u) : mTag(i), mVariants(u) {}

	std::size_t mTag;
	detail::VariadicUnion<Ts...> mVariants;
};

} /*namespace base*/

#endif
