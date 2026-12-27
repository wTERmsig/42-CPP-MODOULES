#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <iterator>
#include "easyfind.hpp"

template <typename T>
static void	tryFind(const T &container, int value)
{
	try
	{
		typename T::const_iterator	it = easyfind(container, value);
		std::cout << value << " found at index "
				  << std::distance(container.begin(), it) << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << value << ": " << e.what() << std::endl;
	}
}

int	main(void)
{
	int	numbers[5] = {10, 20, 30, 20, 50};

	std::cout << "--- vector (20 is there twice: must return the first) ---" << std::endl;
	std::vector<int>	vec(numbers, numbers + 5);
	tryFind(vec, 10);
	tryFind(vec, 20);
	tryFind(vec, 42);

	std::cout << std::endl << "--- list ---" << std::endl;
	std::list<int>	lst(numbers, numbers + 5);
	tryFind(lst, 50);
	tryFind(lst, 42);

	std::cout << std::endl << "--- deque ---" << std::endl;
	std::deque<int>	deq(numbers, numbers + 5);
	tryFind(deq, 30);

	std::cout << std::endl << "--- empty vector ---" << std::endl;
	std::vector<int>	empty;
	tryFind(empty, 1);

	std::cout << std::endl << "--- change the value with the iterator ---" << std::endl;
	*easyfind(vec, 30) = 42;
	tryFind(vec, 42);
	return (0);
}
