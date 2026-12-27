#include <iostream>
#include <string>
#include "Array.hpp"

template <typename T>
static void	print(const std::string &name, const Array<T> &array)
{
	std::cout << name << " (size " << array.size() << "):";
	for (unsigned int i = 0; i < array.size(); i ++)
		std::cout << " " << array[i];
	std::cout << std::endl;
}

int	main(void)
{
	std::cout << "--- constructors ---" << std::endl;
	Array<int>			empty;
	Array<int>			numbers(5);
	Array<std::string>	words(2);
	print("empty", empty);
	print("numbers", numbers);

	std::cout << std::endl << "--- write with [] ---" << std::endl;
	for (unsigned int i = 0; i < numbers.size(); i ++)
		numbers[i] = i * 10;
	words[0] = "hello";
	words[1] = "42";
	print("numbers", numbers);
	print("words", words);

	std::cout << std::endl << "--- deep copy (copy constructor) ---" << std::endl;
	Array<int>	copy(numbers);
	copy[0] = 999;
	print("numbers", numbers);
	print("copy", copy);

	std::cout << std::endl << "--- deep copy (assignment) ---" << std::endl;
	Array<int>	assigned(2);
	assigned = numbers;
	numbers[1] = -1;
	print("numbers", numbers);
	print("assigned", assigned);

	std::cout << std::endl << "--- out of bounds ---" << std::endl;
	try
	{
		numbers[5] = 0;
	}
	catch (std::exception &e)
	{
		std::cout << "numbers[5]: " << e.what() << std::endl;
	}
	try
	{
		numbers[-2] = 0;
	}
	catch (std::exception &e)
	{
		std::cout << "numbers[-2]: " << e.what() << std::endl;
	}
	try
	{
		empty[0] = 0;
	}
	catch (std::exception &e)
	{
		std::cout << "empty[0]: " << e.what() << std::endl;
	}
	return (0);
}
