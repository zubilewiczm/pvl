#ifndef D_PVL_TYPESYSY_CONJ_H
#define D_PVL_TYPESYSY_CONJ_H

#include "Prop.h"
#include "Theory.h"

namespace pvl {
namespace typesys {

class Conj : public Theory::TypeDef
{
public:
	bool matches(const Type& t) const override;
	Type newT(Prop&, Prop&);
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
