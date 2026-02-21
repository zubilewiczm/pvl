#ifndef D_PVL_TYPESYSY_PROP_H
#define D_PVL_TYPESYSY_PROP_H

#include "Theory.h"

namespace pvl {
namespace typesys {

class Prop : public Theory::TypeDef
{
public:
	bool matches(const Type& t) const override;
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
