#include "PhoneBook.hpp"
#include <iomanip>
#include <iostream>

PhoneBook::PhoneBook(void) : _next(0), _count(0)
{
}

PhoneBook::~PhoneBook(void)
{
}

std::string	PhoneBook::_truncate(const std::string &str)
{
	if (str.length() > 10)
		return (str.substr(0, 9) + ".");
	return (str);
}

void	PhoneBook::addContact(const Contact &newContact)
{
	_contact[_next] = newContact;
	_next = (_next + 1) % _capacity;
	if (_count < _capacity)
		++_count;
}

void	PhoneBook::_header(void) const
{
	std::cout << std::right
		<< std::setw(10) << "Index" << "|"
		<< std::setw(10) << "First Name" << "|"
		<< std::setw(10) << "Last Name" << "|"
		<< std::setw(10) << "Nickname" << std::endl;
}

void	PhoneBook::_headerItem(void) const
{
	for (int i = 0; i < _count; ++i)
	{
		std::cout << std::right
			<< std::setw(10) << i << "|"
			<< std::setw(10) << _truncate(_contact[i].getFirstName()) << "|"
			<< std::setw(10) << _truncate(_contact[i].getLastName()) << "|"
			<< std::setw(10) << _truncate(_contact[i].getNickname()) << std::endl;
	}
}

void	PhoneBook::_individualDisplay(int index) const
{
	std::cout << std::left << std::setw(15) << "First name" << ": " << _contact[index].getFirstName() << std::endl;
	std::cout << std::left << std::setw(15) << "Last name" << ": " << _contact[index].getLastName() << std::endl;
	std::cout << std::left << std::setw(15) << "Nickname" << ": " << _contact[index].getNickname() << std::endl;
	std::cout << std::left << std::setw(15) << "Phone number" << ": " << _contact[index].getPhoneNumber() << std::endl;
	std::cout << std::left << std::setw(15) << "Darkest secret" << ": " << _contact[index].getDarkestSecret() << std::endl;
}

void	PhoneBook::searchPhoneBook(void) const
{
	std::string	input;
	int			index;

	if (_count == 0)
	{
		std::cout << "The phonebook is empty." << std::endl;
		return ;
	}
	_header();
	_headerItem();
	std::cout << "Index: ";
	if (!std::getline(std::cin, input))
		return ;
	if (input.length() != 1 || input[0] < '0' || input[0] >= '0' + _count)
	{
		std::cout << "Invalid index." << std::endl;
		return ;
	}
	index = input[0] - '0';
	_individualDisplay(index);
}
