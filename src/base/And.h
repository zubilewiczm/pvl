#ifndef DEF_BASE_AND_H
#define DEF_BASE_AND_H

#include <tuple>
#include <utility>

namespace base {

template<typename... Ts>
class And
{
	template<std::size_t I>
	using T = std::tuple_element_t<I, std::tuple<Ts...>>;

public:
	And() = delete;
	template<typename... Ss>
	And(Ss&&... ts) : mComponents(std::forward<Ss>(ts)...)
	{
	}

	static constexpr And intro(Ts&&... ts) { return And(std::forward<Ts>(ts)...); }

	template<std::size_t I>
	constexpr T<I - 1> elim()
	{
		static_assert(I > 0, "elim accepts only strictly positive indexes");
		return std::get<I - 1>(mComponents);
	}

private:
	std::tuple<Ts...> mComponents;
};

} /*namespace base*/

#endif
