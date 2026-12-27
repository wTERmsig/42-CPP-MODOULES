#include "Form.hpp"

Form::Form(void) : _name("default"), _signed(false), _signGrade(150), _execGrade(150)
{
}

Form::Form(const std::string &name, int signGrade, int execGrade)
	: _name(name), _signed(false), _signGrade(signGrade), _execGrade(execGrade)
{
	if (signGrade < 1 || execGrade < 1)
		throw GradeTooHighException();
	if (signGrade > 150 || execGrade > 150)
		throw GradeTooLowException();
}

Form::Form(const Form &other)
	: _name(other._name), _signed(other._signed),
	  _signGrade(other._signGrade), _execGrade(other._execGrade)
{
}

// every other attribute is const, so only the signed status can be copied
Form	&Form::operator=(const Form &other)
{
	if (this != &other)
		this->_signed = other._signed;
	return (*this);
}

Form::~Form(void)
{
}

const std::string	&Form::getName() const
{
	return (_name);
}

bool	Form::getSigned() const
{
	return (_signed);
}

int	Form::getSignGrade() const
{
	return (_signGrade);
}

int	Form::getExecGrade() const
{
	return (_execGrade);
}

// bigger number = lower grade
void	Form::beSigned(const Bureaucrat &bureaucrat)
{
	if (bureaucrat.getGrade() > _signGrade)
		throw GradeTooLowException();
	this->_signed = true;
}

// ---------- exceptions

const char	*Form::GradeTooHighException::what() const throw()
{
	return ("form grade is too high");
}

const char	*Form::GradeTooLowException::what() const throw()
{
	return ("grade is too low");
}

std::ostream	&operator<<(std::ostream &os, const Form &form)
{
	os << "form " << form.getName()
	   << ", signed: " << (form.getSigned() ? "yes" : "no")
	   << ", grade to sign: " << form.getSignGrade()
	   << ", grade to execute: " << form.getExecGrade();
	return (os);
}
