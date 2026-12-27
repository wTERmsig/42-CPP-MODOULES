#include <cstdlib>
#include <ctime>
#include "Bureaucrat.hpp"
#include "Intern.hpp"

int	main(void)
{
	std::srand(std::time(NULL));

	Intern		someRandomIntern;
	Bureaucrat	boss("Boss", 1);
	std::string	names[4] = {"robotomy request", "shrubbery creation",
							"presidential pardon", "coffee making"};

	for (int i = 0; i < 4; i ++)
	{
		std::cout << "--- " << names[i] << " ---" << std::endl;
		AForm	*form = someRandomIntern.makeForm(names[i], "Bender");

		if (form != NULL)
		{
			std::cout << *form << std::endl;
			boss.signForm(*form);
			boss.executeForm(*form);
			delete form;
		}
		std::cout << std::endl;
	}
	return (0);
}
