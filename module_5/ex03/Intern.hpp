#ifndef INTERN_HPP
# define INTERN_HPP
# include <string>
# include "AForm.hpp"

class Intern
{
	private :
		AForm *makeShrubbery(const std::string &target) const;
		AForm *makeRobotomy(const std::string &target) const;
		AForm *makePardon(const std::string &target) const;

	public :
		Intern(void);
		Intern(const Intern &other);
		Intern &operator=(const Intern &other);
		~Intern(void);

		AForm *makeForm(const std::string &name, const std::string &target) const;
};

#endif
