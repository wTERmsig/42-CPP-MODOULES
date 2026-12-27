#include <iostream>
#include <string>
#include "whatever.hpp"

// "::" means "my function", not std::swap / std::min / std::max
int	main(void)
{
	std::cout << "--- subject test ---" << std::endl;
	int	a = 2;
	int	b = 3;

	::swap(a, b);
	std::cout << "a = " << a << ", b = " << b << std::endl;
	std::cout << "min( a, b ) = " << ::min(a, b) << std::endl;
	std::cout << "max( a, b ) = " << ::max(a, b) << std::endl;

	std::string	c = "chaine1";
	std::string	d = "chaine2";

	::swap(c, d);
	std::cout << "c = " << c << ", d = " << d << std::endl;
	std::cout << "min( c, d ) = " << ::min(c, d) << std::endl;
	std::cout << "max( c, d ) = " << ::max(c, d) << std::endl;

	std::cout << std::endl << "--- equal values: returns the second one ---" << std::endl;
	int	x = 5;
	int	y = 5;

	std::cout << "min is y? " << (&::min(x, y) == &y ? "yes" : "no") << std::endl;
	std::cout << "max is y? " << (&::max(x, y) == &y ? "yes" : "no") << std::endl;
	return (0);
}
