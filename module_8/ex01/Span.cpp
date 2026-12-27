#include "Span.hpp"
#include <algorithm>

Span::Span(void) : _max(0)
{
}

Span::Span(unsigned int n) : _max(n)
{
}

Span::Span(const Span &other) : _max(other._max), _numbers(other._numbers)
{
}

Span	&Span::operator=(const Span &other)
{
	if (this != &other)
	{
		this->_max = other._max;
		this->_numbers = other._numbers;
	}
	return (*this);
}

Span::~Span(void)
{
}

void	Span::addNumber(int number)
{
	if (_numbers.size() >= _max)
		throw FullException();
	this->_numbers.push_back(number);
}

// after sorting, the closest two numbers are always next to each other
// (long: INT_MAX - INT_MIN does not fit in an int)
unsigned int	Span::shortestSpan() const
{
	if (_numbers.size() < 2)
		throw NoSpanException();

	std::vector<int>	sorted(_numbers);
	std::sort(sorted.begin(), sorted.end());

	long	shortest = static_cast<long>(sorted[1]) - sorted[0];
	for (size_t i = 2; i < sorted.size(); i ++)
	{
		long	span = static_cast<long>(sorted[i]) - sorted[i - 1];
		shortest = std::min(shortest, span);
	}
	return (static_cast<unsigned int>(shortest));
}

unsigned int	Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw NoSpanException();

	long	min = *std::min_element(_numbers.begin(), _numbers.end());
	long	max = *std::max_element(_numbers.begin(), _numbers.end());
	return (static_cast<unsigned int>(max - min));
}

// ---------- exceptions

const char	*Span::FullException::what() const throw()
{
	return ("span is full");
}

const char	*Span::NoSpanException::what() const throw()
{
	return ("not enough numbers to find a span");
}
