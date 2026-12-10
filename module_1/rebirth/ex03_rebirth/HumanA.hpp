#ifndef HUMANA_HPP
# define HUMANA_HPP
# include <iostream>
# include <string>
# include "Weapon.hpp"

class HumanA
{
	protected :
		std::string	_name;
		Weapon		&_weapon;

	public :
		HumanA(std::string _name, Weapon &weapon);
		~HumanA();

		void	attack() const;
};

#endif
