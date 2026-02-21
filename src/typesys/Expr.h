#ifndef D_PVL_TYPESYS_EXPR_H
#define D_PVL_TYPESYS_EXPR_H

namespace pvl {
namespace typesys {

class Expr
{
public:
	bool equal(const Expr& other) const;
	void induct();
	void subs();
	void type();
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
