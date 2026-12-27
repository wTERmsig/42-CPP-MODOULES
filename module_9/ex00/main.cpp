#include <iostream>
#include "BitcoinExchange.hpp"

int	main(int argc, char **argv)
{
	BitcoinExchange	btc;

	if (argc != 2)
	{
		std::cerr << "Error: could not open file." << std::endl;
		return (1);
	}
	if (!btc.loadDatabase("data.csv"))
	{
		std::cerr << "Error: could not open database (data.csv)." << std::endl;
		return (1);
	}
	if (!btc.processInput(argv[1]))
	{
		std::cerr << "Error: could not open file." << std::endl;
		return (1);
	}
	return (0);
}
