#include <cstdio>
#include <string>

#include "base/And.h"
#include "base/Or.h"

using namespace base;

int main()
{
	int x = 6;
	double y = 44.5;

	And<int, double> both(x, y);
	std::printf("%d\n", both.elim<1>());
	std::printf("%f\n", both.elim<2>());

	And<int, double> both2 = And<int, double>::intro(124, -9.3);
	std::printf("%d\n", both2.elim<1>());
	std::printf("%f\n", both2.elim<2>());

	Or<int, double> oneof = Or<int, double>::intro<1>(23);
	const std::string foo = oneof.elim<std::string>(
		[](int x) { return std::to_string(x) + "i"; },
		[](double x) { return std::to_string(x) + "f"; });
	std::printf("%s\n", foo.c_str());

	oneof = Or<int, double>::intro<2>(23);
	const std::string foo2 = oneof.elim<std::string>(
		[](int x) { return std::to_string(x) + "i"; },
		[](double x) { return std::to_string(x) + "f"; });
	std::printf("%s\n", foo2.c_str());
	return 0;
}
