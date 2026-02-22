#ifndef D_PVL_TYPESYS_TYPE_H
#define D_PVL_TYPESYS_TYPE_H

#include "TypeDef.h"

namespace pvl {
namespace typesys {

class Type : public TypeDef<Type>
{
private:
	bool equal(const Type& /*other*/) const override = 0;
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
