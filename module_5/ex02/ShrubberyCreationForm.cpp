#include "ShrubberyCreationForm.hpp"
#include <fstream>

ShrubberyCreationForm::ShrubberyCreationForm(void) : AForm("ShrubberyCreationForm", 145, 137), _target("default")
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
	: AForm("ShrubberyCreationForm", 145, 137), _target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &other)
	: AForm(other), _target(other._target)
{
}

ShrubberyCreationForm	&ShrubberyCreationForm::operator=(const ShrubberyCreationForm &other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		this->_target = other._target;
	}
	return (*this);
}

ShrubberyCreationForm::~ShrubberyCreationForm(void)
{
}

void	ShrubberyCreationForm::action() const
{
	std::string		filename = _target + "_shrubbery";
	std::ofstream	file(filename.c_str());

	if (!file.is_open())
		throw FileException();
	for (int i = 0; i < 3; i ++)
	{
		file << "       *       " << std::endl;
		file << "      /|\\      " << std::endl;
		file << "     /*|o\\     " << std::endl;
		file << "    /o | *\\    " << std::endl;
		file << "   /*  |  o\\   " << std::endl;
		file << "  /___o|*___\\  " << std::endl;
		file << "      |||      " << std::endl;
		file << std::endl;
	}
	file.close();
}

const char	*ShrubberyCreationForm::FileException::what() const throw()
{
	return ("the shrubbery file could not be opened");
}
