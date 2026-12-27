#include "Intern.hpp"
#include <iostream>
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

Intern::Intern(void)
{
}

// an intern has no attribute, so there is nothing to copy
Intern::Intern(const Intern &other)
{
	(void)other;
}

Intern	&Intern::operator=(const Intern &other)
{
	(void)other;
	return (*this);
}

Intern::~Intern(void)
{
}

AForm	*Intern::makeShrubbery(const std::string &target) const
{
	return (new ShrubberyCreationForm(target));
}

AForm	*Intern::makeRobotomy(const std::string &target) const
{
	return (new RobotomyRequestForm(target));
}

AForm	*Intern::makePardon(const std::string &target) const
{
	return (new PresidentialPardonForm(target));
}

// names[i] matches makers[i] (array of member function pointers)
// the caller must delete the returned form
AForm	*Intern::makeForm(const std::string &name, const std::string &target) const
{
	std::string	names[3] = {"shrubbery creation", "robotomy request", "presidential pardon"};
	AForm		*(Intern::*makers[3])(const std::string &) const = {
		&Intern::makeShrubbery, &Intern::makeRobotomy, &Intern::makePardon
	};

	for (int i = 0; i < 3; i ++)
	{
		if (names[i] == name)
		{
			std::cout << "Intern creates " << name << std::endl;
			return ((this->*makers[i])(target));
		}
	}
	std::cout << "Intern can't create \"" << name << "\": unknown form name" << std::endl;
	return (NULL);
}
