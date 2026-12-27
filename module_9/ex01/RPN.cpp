#include "RPN.hpp"
#include <climits>
#include <stdexcept>

RPN::RPN(void)
{
}

RPN::RPN(const RPN &other) : _stack(other._stack)
{
}

RPN	&RPN::operator=(const RPN &other)
{
	if (this != &other)
		this->_stack = other._stack;
	return (*this);
}

RPN::~RPN(void)
{
}

// the top of the stack is the RIGHT number: "7 2 -" is 7 - 2
void	RPN::applyOperator(char op)
{
	long	left;
	long	right;
	long	result;

	if (_stack.size() < 2)
		throw std::runtime_error("not enough numbers");
	right = _stack.top();
	_stack.pop();
	left = _stack.top();
	_stack.pop();
	if (op == '+')
		result = left + right;
	else if (op == '-')
		result = left - right;
	else if (op == '*')
		result = left * right;
	else
	{
		if (right == 0)
			throw std::runtime_error("division by zero");
		result = left / right;
	}
	if (result > INT_MAX || result < INT_MIN)
		throw std::runtime_error("overflow");
	_stack.push(static_cast<int>(result));
}

// number: push it. operator: pop two numbers, push the result.
// at the end only the answer must be left
int	RPN::calculate(const std::string &expression)
{
	while (!_stack.empty())
		_stack.pop();
	for (size_t i = 0; i < expression.length(); i ++)
	{
		char	c = expression[i];

		if (c == ' ')
			continue ;
		// every token is one character, so a space (or the end) must follow
		if (i + 1 < expression.length() && expression[i + 1] != ' ')
			throw std::runtime_error("bad token");
		if (c >= '0' && c <= '9')
			_stack.push(c - '0');
		else if (c == '+' || c == '-' || c == '*' || c == '/')
			applyOperator(c);
		else
			throw std::runtime_error("bad token");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("bad expression");
	return (_stack.top());
}
