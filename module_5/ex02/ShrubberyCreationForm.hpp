#ifndef SHRUBBERYCREATIONFORM_HPP
# define SHRUBBERYCREATIONFORM_HPP
# include <string>
# include <exception>
# include "AForm.hpp"

class ShrubberyCreationForm : public AForm
{
	private :
		std::string _target;

		void action() const;

	public :
		ShrubberyCreationForm(void);
		ShrubberyCreationForm(const std::string &target);
		ShrubberyCreationForm(const ShrubberyCreationForm &other);
		ShrubberyCreationForm &operator=(const ShrubberyCreationForm &other);
		~ShrubberyCreationForm(void);

		class FileException : public std::exception
		{
			public :
				const char *what() const throw();
		};
};

#endif
