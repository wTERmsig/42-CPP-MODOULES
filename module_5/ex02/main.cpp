#include <cstdlib>
#include <ctime>
#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

int	main(void)
{
	std::srand(std::time(NULL));

	Bureaucrat				boss("Boss", 1);
	Bureaucrat				middle("Middle", 50);
	Bureaucrat				newbie("Newbie", 150);
	ShrubberyCreationForm	shrubbery("home");
	RobotomyRequestForm		robotomy("Bender");
	PresidentialPardonForm	pardon("Arthur");

	std::cout << "--- forms ---" << std::endl;
	std::cout << shrubbery << std::endl;
	std::cout << robotomy << std::endl;
	std::cout << pardon << std::endl;

	std::cout << std::endl << "--- execute before signing ---" << std::endl;
	boss.executeForm(shrubbery);

	std::cout << std::endl << "--- grade too low to sign ---" << std::endl;
	newbie.signForm(shrubbery);
	middle.signForm(pardon);

	std::cout << std::endl << "--- can sign but can't execute ---" << std::endl;
	middle.signForm(robotomy);
	middle.executeForm(robotomy);

	std::cout << std::endl << "--- shrubbery (see file home_shrubbery) ---" << std::endl;
	middle.signForm(shrubbery);
	middle.executeForm(shrubbery);

	std::cout << std::endl << "--- robotomy, 50% chance ---" << std::endl;
	for (int i = 0; i < 6; i ++)
		boss.executeForm(robotomy);

	std::cout << std::endl << "--- pardon ---" << std::endl;
	boss.signForm(pardon);
	boss.executeForm(pardon);

	std::cout << std::endl << "--- file can't be opened ---" << std::endl;
	ShrubberyCreationForm	badTarget("no_such_dir/home");
	boss.signForm(badTarget);
	boss.executeForm(badTarget);
	return (0);
}
