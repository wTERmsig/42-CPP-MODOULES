#include "Zombie.hpp"

void Zombie::setName(std::string name)
{
	_name = name;
}

Zombie::Zombie(void) : _name("") {}

Zombie::Zombie(std::string name) : _name(name)
{
	std::cout << _name << ": is born" << std::endl;
}
Zombie* zombieHorde(int N, std::string name)
{
	if (N <= 0)
		return (NULL);
	Zombie *horde = new Zombie[N];

	for (int i = 0; i < N; ++i)
		horde[i].setName(name);
	
	return (horde);
}

void	Zombie::announce()
{
	std::cout << _name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}

Zombie::~Zombie(void)
{
	std::cout << _name << ": is destroyed" << std::endl;
}