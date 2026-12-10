#include "Zombie.hpp"

Zombie	*newZombie(std::string name)
{
	return (new class::Zombie(name));
}
