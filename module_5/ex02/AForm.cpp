#include "AForm.hpp"

AForm::AForm(void) : _name("default"), _signed(false), _signGrade(150), _execGrade(150)
{
}

AForm::AForm(const std::string &name, int signGrade, int execGrade)
	: _name(name), _signed(false), _signGrade(signGrade), _execGrade(execGrade)
{
	if (signGrade < 1 || execGrade < 1)
		throw GradeTooHighException();
	if (signGrade > 150 || execGrade > 150)
		throw GradeTooLowException();
}

AForm::AForm(const AForm &other)
	: _name(other._name), _signed(other._signed),
	  _signGrade(other._signGrade), _execGrade(other._execGrade)
{
}

// every other attribute is const, so only the signed status can be copied
AForm	&AForm::operator=(const AForm &other)
{
	if (this != &other)
		this->_signed = other._signed;
	return (*this);
}

AForm::~AForm(void)
{
}

const std::string	&AForm::getName() const
{
	return (_name);
}

bool	AForm::getSigned() const
{
	return (_signed);
}

int	AForm::getSignGrade() const
{
	return (_signGrade);
}

int	AForm::getExecGrade() const
{
	return (_execGrade);
}

// bigger number = lower grade
void	AForm::beSigned(const Bureaucrat &bureaucrat)
{
	if (bureaucrat.getGrade() > _signGrade)
		throw GradeTooLowException();
	this->_signed = true;
}

// check here once, then let the concrete class do its own action
void	AForm::execute(const Bureaucrat &executor) const
{
	if (!_signed)
		throw NotSignedException();
	if (executor.getGrade() > _execGrade)
		throw GradeTooLowException();
	this->action();
}

// ---------- exceptions

const char	*AForm::GradeTooHighException::what() const throw()
{
	return ("form grade is too high");
}

const char	*AForm::GradeTooLowException::what() const throw()
{
	return ("grade is too low");
}

const char	*AForm::NotSignedException::what() const throw()
{
	return ("form is not signed");
}

std::ostream	&operator<<(std::ostream &os, const AForm &form)
{
	os << "form " << form.getName()
	   << ", signed: " << (form.getSigned() ? "yes" : "no")
	   << ", grade to sign: " << form.getSignGrade()
	   << ", grade to execute: " << form.getExecGrade();
	return (os);
}
