#include "ScalarConverter.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <climits>
#include <cfloat>

ScalarConverter::ScalarConverter(void)
{
}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
	(void)other;
}

ScalarConverter	&ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return (*this);
}

ScalarConverter::~ScalarConverter(void)
{
}

// ---------- detect the type

enum	Type
{
	CHAR,
	INT,
	FLOAT,
	DOUBLE,
	INVALID
};

static bool	isDigit(char c)
{
	return (c >= '0' && c <= '9');
}

static Type	detectType(const std::string &s)
{
	size_t	i = 0;
	int		digits = 0;
	int		dots = 0;

	if (s == "nanf" || s == "+inff" || s == "-inff")
		return (FLOAT);
	if (s == "nan" || s == "+inf" || s == "-inf")
		return (DOUBLE);
	if (s.length() == 1 && !isDigit(s[0]))
		return (CHAR);
	if (s.length() == 3 && s[0] == '\'' && s[2] == '\'')
		return (CHAR);
	if (s[i] == '+' || s[i] == '-')
		i ++;
	while (i < s.length() && (isDigit(s[i]) || s[i] == '.'))
	{
		if (s[i] == '.')
			dots ++;
		else
			digits ++;
		i ++;
	}
	if (digits == 0 || dots > 1)
		return (INVALID);
	if (i == s.length())
		return (dots == 0 ? INT : DOUBLE);
	if (dots == 1 && s[i] == 'f' && i + 1 == s.length())
		return (FLOAT);
	return (INVALID);
}

// ---------- print
// double can hold every char, int and float exactly,
// so it is used to check the range before casting down

static bool	isNan(double value)
{
	return (value != value);
}

static bool	isInf(double value)
{
	return (value > DBL_MAX || value < -DBL_MAX);
}

static void	printChar(double value)
{
	std::cout << "char: ";
	if (isNan(value) || value <= -1 || value >= 128)
		std::cout << "impossible" << std::endl;
	else if (value < 32 || value >= 127)
		std::cout << "Non displayable" << std::endl;
	else
		std::cout << "'" << static_cast<char>(value) << "'" << std::endl;
}

static void	printInt(double value)
{
	std::cout << "int: ";
	if (isNan(value) || value <= INT_MIN - 1.0 || value >= INT_MAX + 1.0)
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(value) << std::endl;
}

// whole numbers need ".0" added, the others print normally
static void	printNumber(double value, int precision)
{
	if (isNan(value))
		std::cout << "nan";
	else if (isInf(value))
		std::cout << (value > 0 ? "+inf" : "-inf");
	else if (value > -1e15 && value < 1e15 && value == static_cast<long>(value))
		std::cout << static_cast<long>(value) << ".0";
	else
		std::cout << std::setprecision(precision) << value;
}

static void	printFloat(double value)
{
	std::cout << "float: ";
	if (!isInf(value) && (value > FLT_MAX || value < -FLT_MAX))
	{
		std::cout << "impossible" << std::endl;
		return ;
	}
	printNumber(static_cast<float>(value), 7);
	std::cout << "f" << std::endl;
}

static void	printDouble(double value)
{
	std::cout << "double: ";
	printNumber(value, 15);
	std::cout << std::endl;
}

static void	printAll(double value)
{
	printChar(value);
	printInt(value);
	printFloat(value);
	printDouble(value);
}

static void	printImpossible(void)
{
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
}

// ---------- convert: string -> real type -> the other types

void	ScalarConverter::convert(const std::string &literal)
{
	Type	type = detectType(literal);

	if (type == INVALID)
	{
		std::cout << "Error: not a valid literal" << std::endl;
		return ;
	}
	if (type == CHAR)
	{
		char	c = (literal.length() == 3 ? literal[1] : literal[0]);
		printAll(static_cast<double>(c));
		return ;
	}

	double	d = std::strtod(literal.c_str(), NULL);
	bool	pseudo = (literal.find("inf") != std::string::npos);

	if (isInf(d) && !pseudo)
		printImpossible();
	else if (type == INT && d >= INT_MIN && d <= INT_MAX)
	{
		int	i = static_cast<int>(d);
		printAll(static_cast<double>(i));
	}
	else if (type == FLOAT && (pseudo || isNan(d) || (d >= -FLT_MAX && d <= FLT_MAX)))
	{
		float	f = static_cast<float>(d);
		printAll(static_cast<double>(f));
	}
	else // a double, or an int/float literal too big for its own type
		printAll(d);
}
