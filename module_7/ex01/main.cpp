#include <iostream>
#include <string>
#include "iter.hpp"

template <typename T>
void	print(const T &value)
{
	std::cout << value << " ";
}

template <typename T>
void	addOne(T &value)
{
	value ++;
}

static void	shout(std::string &str)
{
	str += "!";
}

int	main(void)
{
	std::cout << "--- int array (print, add one, print) ---" << std::endl;
	int	numbers[5] = {1, 2, 3, 4, 5};
	iter(numbers, 5, print<int>);
	std::cout << std::endl;
	iter(numbers, 5, addOne<int>);
	iter(numbers, 5, print<int>);
	std::cout << std::endl;

	std::cout << std::endl << "--- string array, normal function ---" << std::endl;
	std::string	words[3] = {"hello", "forty", "two"};
	iter(words, 3, shout);
	iter(words, 3, print<std::string>);
	std::cout << std::endl;

	std::cout << std::endl << "--- const array (read only) ---" << std::endl;
	const double	constants[3] = {3.14, 2.71, 1.41};
	iter(constants, 3, print<double>);
	std::cout << std::endl;
	// iter(constants, 3, addOne<double>);	// must not compile

	std::cout << std::endl << "--- length 0 (prints nothing) ---" << std::endl;
	iter(numbers, 0, print<int>);
	std::cout << std::endl;
	return (0);
}
