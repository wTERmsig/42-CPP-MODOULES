#include <iostream>
#include <string>
#include <ctime>
#include "PmergeMe.hpp"

static void	printTime(int count, const std::string &name, clock_t start, clock_t end)
{
	double	us = static_cast<double>(end - start) * 1000000 / CLOCKS_PER_SEC;

	std::cout << "Time to process a range of " << count << " elements with "
			  << name << " : " << us << " us" << std::endl;
}

int	main(int argc, char **argv)
{
	PmergeMe	sorter;

	if (argc < 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	try
	{
		clock_t	start = std::clock();
		sorter.runVector(argc, argv);
		clock_t	middle = std::clock();
		sorter.runDeque(argc, argv);
		clock_t	end = std::clock();

		std::cout << "Before:";
		for (int i = 1; i < argc; i ++)
			std::cout << " " << argv[i];
		std::cout << std::endl << "After: ";
		for (size_t i = 0; i < sorter.getVector().size(); i ++)
			std::cout << " " << sorter.getVector()[i];
		std::cout << std::endl;

		std::cout.setf(std::ios::fixed);
		std::cout.precision(0);
		printTime(argc - 1, "std::vector", start, middle);
		printTime(argc - 1, "std::deque ", middle, end);
	}
	catch (std::exception &e)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	return (0);
}
