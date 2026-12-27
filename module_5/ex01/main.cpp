#include "Bureaucrat.hpp"
#include "Form.hpp"

static void	tryCreate(const std::string &name, int signGrade, int execGrade)
{
	try
	{
		Form	f(name, signGrade, execGrade);
		std::cout << "created: " << f << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << name << " failed: " << e.what() << std::endl;
	}
}

int	main(void)
{
	std::cout << "--- constructor ---" << std::endl;
	tryCreate("OkForm", 1, 150);
	tryCreate("SignTooHigh", 0, 50);
	tryCreate("SignTooLow", 151, 50);
	tryCreate("ExecTooHigh", 50, 0);
	tryCreate("ExecTooLow", 50, 151);

	std::cout << std::endl << "--- signForm ---" << std::endl;
	Bureaucrat	boss("Boss", 1);
	Bureaucrat	exact("Exact", 50);
	Bureaucrat	low("Low", 51);
	Form		tax("TaxForm", 50, 20);
	Form		leave("LeaveForm", 50, 20);

	std::cout << tax << std::endl;
	low.signForm(tax);
	std::cout << tax << std::endl;
	exact.signForm(tax);
	std::cout << tax << std::endl;
	boss.signForm(leave);

	std::cout << std::endl << "--- beSigned called directly ---" << std::endl;
	try
	{
		Form	secret("SecretForm", 1, 1);
		secret.beSigned(low);
	}
	catch (Form::GradeTooLowException &e)
	{
		std::cout << "error: " << e.what() << std::endl;
	}

	std::cout << std::endl << "--- copy ---" << std::endl;
	Form	copy(tax);
	std::cout << copy << std::endl;
	return (0);
}
