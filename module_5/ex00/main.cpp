#include "Bureaucrat.hpp"

static void	tryCreate(const std::string &name, int grade)
{
	try
	{
		Bureaucrat	b(name, grade);
		std::cout << "created: " << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << name << " (" << grade << ") failed: " << e.what() << std::endl;
	}
}

int	main(void)
{
	std::cout << "--- constructor ---" << std::endl;
	tryCreate("Boss", 1);
	tryCreate("Newbie", 150);
	tryCreate("TooHigh", 0);
	tryCreate("TooLow", 151);
	tryCreate("Negative", -42);

	std::cout << std::endl << "--- increment (3 -> 2 -> 1 -> error) ---" << std::endl;
	Bureaucrat	bob("Bob", 3);
	try
	{
		for (int i = 0; i < 3; i ++)
		{
			std::cout << bob << std::endl;
			bob.incrementGrade();
		}
	}
	catch (std::exception &e)
	{
		std::cout << "error: " << e.what() << std::endl;
	}
	std::cout << "after the error: " << bob << std::endl;

	std::cout << std::endl << "--- decrement (149 -> 150 -> error) ---" << std::endl;
	Bureaucrat	jim("Jim", 149);
	try
	{
		jim.decrementGrade();
		std::cout << jim << std::endl;
		jim.decrementGrade();
	}
	catch (Bureaucrat::GradeTooLowException &e)
	{
		std::cout << "error: " << e.what() << std::endl;
	}

	std::cout << std::endl << "--- copy ---" << std::endl;
	Bureaucrat	copy(bob);
	std::cout << "copy constructor: " << copy << std::endl;
	copy = jim;
	std::cout << "assignment (name stays, grade changes): " << copy << std::endl;
	return (0);
}
