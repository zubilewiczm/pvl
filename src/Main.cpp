#include <cstdio>

#include "mem/Array.h"

using namespace pvl;

int main()
{
	const mem::Array<int> array{1, 2, 3, 4, 5}; /* NOLINT */
	int x{};
	for (int i = -14; i < 20; ++i) { /* NOLINT */
		const mem::Array<int>::SafeConstRef value = array.at(i);
		value.ifOkElse(
			[&](const int& value) {
				x = value;
			},
			[&](mem::Array<int>::OutOfBounds error) {
				printf("err : out of bounds (%lu)\n", error.idx);
			});
		printf("x = %d\n", x);
	}
	return 0;
}
