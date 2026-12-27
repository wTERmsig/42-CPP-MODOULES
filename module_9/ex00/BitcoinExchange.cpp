#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>

BitcoinExchange::BitcoinExchange(void)
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _rates(other._rates)
{
}

BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		this->_rates = other._rates;
	return (*this);
}

BitcoinExchange::~BitcoinExchange(void)
{
}

// ---------- checks

// format must be YYYY-MM-DD and the day must exist (leap years too)
bool	BitcoinExchange::isValidDate(const std::string &date) const
{
	int	days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	if (date.length() != 10)
		return (false);
	for (int i = 0; i < 10; i ++)
	{
		if (i == 4 || i == 7)
		{
			if (date[i] != '-')
				return (false);
		}
		else if (date[i] < '0' || date[i] > '9')
			return (false);
	}

	int	year = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day = std::atoi(date.substr(8, 2).c_str());

	if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
		days[1] = 29;
	if (month < 1 || month > 12)
		return (false);
	return (day >= 1 && day <= days[month - 1]);
}

// optional sign, digits, at most one dot with digits on both sides
bool	BitcoinExchange::isNumber(const std::string &str) const
{
	size_t	i = 0;
	int		dots = 0;

	if (str[0] == '+' || str[0] == '-')
		i ++;
	if (i == str.length() || str[i] == '.' || str[str.length() - 1] == '.')
		return (false);
	for (; i < str.length(); i ++)
	{
		if (str[i] == '.')
			dots ++;
		else if (str[i] < '0' || str[i] > '9')
			return (false);
	}
	return (dots <= 1);
}

// ---------- database

// each line is "date,rate"
bool	BitcoinExchange::loadDatabase(const std::string &filename)
{
	std::ifstream	file(filename.c_str());
	std::string		line;

	if (!file.is_open())
		return (false);
	while (std::getline(file, line))
	{
		size_t	comma = line.find(',');

		if (comma == std::string::npos)
			continue ;
		std::string	date = line.substr(0, comma);
		if (isValidDate(date)) // the header line is skipped here
			this->_rates[date] = std::strtod(line.substr(comma + 1).c_str(), NULL);
	}
	return (true);
}

// ---------- input

void	BitcoinExchange::processLine(const std::string &line) const
{
	size_t	pipe = line.find(" | ");

	if (pipe == std::string::npos)
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

	std::string	date = line.substr(0, pipe);
	std::string	valueStr = line.substr(pipe + 3);

	if (!isValidDate(date) || !isNumber(valueStr))
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

	double	value = std::strtod(valueStr.c_str(), NULL);

	if (value < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return ;
	}
	if (value > 1000)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return ;
	}

	// a map is sorted by key, and YYYY-MM-DD strings sort like real dates.
	// upper_bound = first date AFTER ours, so the one before it is
	// the same date or the closest lower date
	std::map<std::string, double>::const_iterator	it = _rates.upper_bound(date);

	if (it == _rates.begin())
	{
		std::cerr << "Error: no rate before this date => " << date << std::endl;
		return ;
	}
	--it;
	std::cout << date << " => " << value << " = " << value * it->second << std::endl;
}

bool	BitcoinExchange::processInput(const std::string &filename) const
{
	std::ifstream	file(filename.c_str());
	std::string		line;
	bool			first = true;

	if (!file.is_open())
		return (false);
	std::cout.precision(10);
	while (std::getline(file, line))
	{
		if (!first || line != "date | value")
			processLine(line);
		first = false;
	}
	return (true);
}
