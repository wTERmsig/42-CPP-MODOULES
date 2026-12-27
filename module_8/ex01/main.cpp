#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <vector>
#include <list>
#include "Span.hpp"

static void	printSpans(const Span &sp)
{
	try
	{
		unsigned int	shortest = sp.shortestSpan();
		unsigned int	longest = sp.longestSpan();

		std::cout << "shortest: " << shortest << std::endl;
		std::cout << "longest:  " << longest << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "error: " << e.what() << std::endl;
	}
}

int	main(void)
{
	std::srand(std::time(NULL));

	std::cout << "--- subject test (2 and 14) ---" << std::endl;
	Span	sp = Span(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	printSpans(sp);

	std::cout << std::endl << "--- add to a full span ---" << std::endl;
	try
	{
		sp.addNumber(42);
	}
	catch (std::exception &e)
	{
		std::cout << "error: " << e.what() << std::endl;
	}

	std::cout << std::endl << "--- 0 then 1 number ---" << std::endl;
	Span	small(1);
	printSpans(small);
	small.addNumber(1);
	printSpans(small);

	std::cout << std::endl << "--- INT_MIN and INT_MAX (4294967295) ---" << std::endl;
	Span	limits(2);
	limits.addNumber(INT_MAX);
	limits.addNumber(INT_MIN);
	printSpans(limits);

	std::cout << std::endl << "--- 100000 random numbers in one call ---" << std::endl;
	std::vector<int>	random;
	for (int i = 0; i < 100000; i ++)
		random.push_back(std::rand());
	Span	big(100000);
	big.addNumbers(random.begin(), random.end());
	printSpans(big);

	std::cout << std::endl << "--- range from a list (10 and 90) ---" << std::endl;
	std::list<int>	lst;
	lst.push_back(100);
	lst.push_back(10);
	lst.push_back(20);
	Span	fromList(4);
	fromList.addNumbers(lst.begin(), lst.end());
	printSpans(fromList);

	std::cout << std::endl << "--- range too big for the room left ---" << std::endl;
	try
	{
		fromList.addNumbers(lst.begin(), lst.end());
	}
	catch (std::exception &e)
	{
		std::cout << "error: " << e.what() << std::endl;
	}
	return (0);
}
