#ifndef D_PVL_TYPESYS_INTERFACES_TAGGEDCOMPARABLE_H
#define D_PVL_TYPESYS_INTERFACES_TAGGEDCOMPARABLE_H

namespace pvl {
namespace typesys {

template<typename ComparableTagT>
class ITaggedComparable
{
public:
	ITaggedComparable() = default;
	virtual ~ITaggedComparable() = default;

	ITaggedComparable(const ITaggedComparable&) = default;
	ITaggedComparable(ITaggedComparable&&) = default;
	ITaggedComparable& operator=(const ITaggedComparable&) = default;
	ITaggedComparable& operator=(ITaggedComparable&&) = default;

	bool equal(ITaggedComparable<ComparableTagT>& other) const
	{
		return getTag() == other.getTag() && equalImpl(other);
	}

private:
	virtual const ComparableTagT& getTag() const = 0;
	virtual bool equalImpl(const ITaggedComparable<ComparableTagT>& other) const = 0;
};

} /*namespace typesys*/
} /*namespace pvl*/

#endif
