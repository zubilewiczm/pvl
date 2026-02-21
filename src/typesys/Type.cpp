#include "Type.h"

#include <cstddef>

#include "Expr.h"

namespace pvl {
namespace typesys {

bool Type::equal(const Type& other) const
{
	if (&mDefinition != &other.mDefinition) {
		return false;
	}
	if (mDependencies.size() != other.mDependencies.size()) {
		return false;
	}
	for (std::size_t i = 0; mDependencies.isInBounds(i); ++i) {
		const Type& dep = mDependencies[i];
		if (!dep.equal(other.mDependencies[i])) {
			return false;
		}
	}
	if (mParameters.size() != other.mDependencies.size()) {
		return false;
	}
	for (std::size_t i = 0; mParameters.isInBounds(i); ++i) {
		const Expr& expr = mParameters[i];
		if (!expr.equal(other.mParameters[i])) {
			return false;
		}
	}
	return true;
}

} /*namespace typesys*/
} /*namespace pvl*/
