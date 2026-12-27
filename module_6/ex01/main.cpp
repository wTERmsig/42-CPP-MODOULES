#include <iostream>
#include "Serializer.hpp"

int	main(void)
{
	Data		data("Zaphod", 42);
	uintptr_t	raw = Serializer::serialize(&data);
	Data		*ptr = Serializer::deserialize(raw);

	std::cout << "original pointer : " << &data << std::endl;
	std::cout << "serialized       : " << raw << std::endl;
	std::cout << "deserialized     : " << ptr << std::endl;
	std::cout << "same pointer?      " << (ptr == &data ? "yes" : "no") << std::endl;
	std::cout << "data             : " << ptr->name << ", " << ptr->age << std::endl;
	return (0);
}
