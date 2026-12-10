#include <iostream>

int main(void)
{
	std::string str = "HI THIS IS BRAIN";
	std::string *strPtr = &str;
	std::string &strRef = str;
	// strRef is another name of str, while both contain the same adddr. 

	std::cout << "address of str    : " << &str << std::endl;
	std::cout << "address in strPtr : " << strPtr << std::endl;
	std::cout << "address of strRef : " << &strRef << std::endl;

	std::cout << "value of str      : " << str << std::endl;
	std::cout << "value at strPtr   : " << *strPtr << std::endl;
	std::cout << "value of strRef   : " << strRef << std::endl;
	return (0);
}
