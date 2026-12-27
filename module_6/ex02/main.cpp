#include <iostream>
#include <cstdlib>
#include <ctime>
#include "functions.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

int	main(void)
{
	std::srand(std::time(NULL));

	std::cout << "--- known types (must print A A B B C C) ---" << std::endl;
	A	a;
	B	b;
	C	c;
	identify(&a);
	identify(a);
	identify(&b);
	identify(b);
	identify(&c);
	identify(c);

	std::cout << std::endl << "--- random types (pointer and reference must match) ---" << std::endl;
	for (int i = 0; i < 5; i ++)
	{
		Base	*p = generate();

		std::cout << "pointer:   ";
		identify(p);
		std::cout << "reference: ";
		identify(*p);
		delete p;
	}

	std::cout << std::endl << "--- NULL pointer ---" << std::endl;
	Base	*null = NULL;
	identify(null);
	return (0);
}
