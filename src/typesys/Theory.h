#ifndef D_PVL_TYPESYS_THEORY_H
#define D_PVL_TYPESYS_THEORY_H

#include <memory>

#include "../mem/EArray.h"

namespace pvl {
namespace typesys {

class Type;

class Theory
{
public:
	class TypeDef
	{
	public:
		TypeDef() = default;
		virtual ~TypeDef() = default;

		TypeDef(const TypeDef&) = default;
		TypeDef(TypeDef&&) = default;
		TypeDef& operator=(const TypeDef&) = default;
		TypeDef& operator=(TypeDef&&) = default;

		virtual bool matches(const Type& t) const = 0;
		/* ...etc, tbd... */
	};

public:
	void addTypeInfo(/* ... */);

private:
	mem::EArray<std::unique_ptr<TypeDef>> mTypeInfo;
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
