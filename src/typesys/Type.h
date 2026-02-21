#ifndef D_PVL_TYPESYS_TYPE_H
#define D_PVL_TYPESYS_TYPE_H

#include "../mem/Array.h"
#include "../mem/Ref.h"

#include "Theory.h"

namespace pvl {
namespace typesys {

class Expr;

class Type
{
public:
	bool equal(const Type& other) const;
	void subs();

private:
	mem::CRef<Theory::TypeDef> mDefinition;
	mem::Array<mem::Ref<Type>> mDependencies;
	mem::Array<mem::Ref<Expr>> mParameters;
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
