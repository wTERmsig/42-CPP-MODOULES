#include "Data.hpp"

Data::Data(void) : name("default"), age(0)
{
}

Data::Data(const std::string &name, int age) : name(name), age(age)
{
}

Data::Data(const Data &other) : name(other.name), age(other.age)
{
}

Data	&Data::operator=(const Data &other)
{
	if (this != &other)
	{
		this->name = other.name;
		this->age = other.age;
	}
	return (*this);
}

Data::~Data(void)
{
}
