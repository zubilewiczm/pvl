#ifndef D_PVL_TYPESYS_TYPEDEF_H
#define D_PVL_TYPESYS_TYPEDEF_H

#include <type_traits>
#include <utility>

#include "comparable_tags/DicretelyComparable.h"
#include "interfaces/ITaggedComparable.h"

namespace pvl {
namespace typesys {

/* clang-format off */
struct TypeTag : public DiscretelyComparable<TypeTag> {};
/* clang-format on */

template<typename TypeT, typename BaseT>
class TypeDef;

template<typename TypeT, typename BaseT>
class TypeDefImpl : public BaseT
{
private:
	template<typename... ArgsT>
	explicit TypeDefImpl(ArgsT&&... args) : BaseT(std::forward<ArgsT>(args)...)
	{
	}

	const TypeTag& getTag() const override
	{
		static TypeTag sTypeTag{};
		return sTypeTag;
	}

	bool equalImpl(const ITaggedComparable<TypeTag>& other) const override
	{
		return equal(static_cast<const TypeT&>(other));
	}

	virtual bool equal(const TypeT& other) const = 0;
	friend class TypeDef<TypeT, BaseT>;
};

template<typename TypeT, typename BaseT = ITaggedComparable<TypeTag>>
class TypeDef : public TypeDefImpl<TypeT, BaseT>
{
	static_assert(std::is_base_of<ITaggedComparable<TypeTag>, BaseT>::value,
		"The base class must implement the ITaggedComparable interface with the TypeTag as the "
		"parameter.");

private:
	template<typename... ArgsT>
	explicit TypeDef(ArgsT&&... args)
		: TypeDefImpl<TypeT, BaseT>(std::forward<ArgsT>(args)...)
	{
	}

	friend TypeT;
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
