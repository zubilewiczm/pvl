#ifndef D_PVL_TYPESYS_DICRETELYCOMPARABLE_H
#define D_PVL_TYPESYS_DICRETELYCOMPARABLE_H

namespace pvl {
namespace typesys {

template<typename TagT>
class DiscretelyComparable
{
public:
	bool operator==(const TagT& other) const { return this == &other; }

private:
	DiscretelyComparable() = default;
	friend TagT;
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
