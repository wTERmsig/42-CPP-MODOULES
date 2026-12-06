#include "Contact.hpp"
#include "PhoneBook.hpp"
#include <cctype>
#include <iostream>
#include <string>

static bool	isBlank(const std::string &str)
{
	for (std::string::size_type i = 0; i < str.length(); ++i)
	{
		if (!std::isspace(static_cast<unsigned char>(str[i])))
			return (false);
	}
	return (true);
}

static bool	promptField(const std::string &label, std::string &out)
{
	while (true)
	{
		std::cout << label;
		if (!std::getline(std::cin, out))
			return (false);
		if (!isBlank(out))
			return (true);
		std::cout << "Field cannot be empty." << std::endl;
	}
}

static bool	fillNewContact(Contact &newContact)
{
	std::string	tmp;

	if (!promptField("First name: ", tmp))
		return (false);
	newContact.setFirstName(tmp);
	if (!promptField("Last name: ", tmp))
		return (false);
	newContact.setLastName(tmp);
	if (!promptField("Nickname: ", tmp))
		return (false);
	newContact.setNickname(tmp);
	if (!promptField("Phone number: ", tmp))
		return (false);
	newContact.setPhoneNumber(tmp);
	if (!promptField("Darkest secret: ", tmp))
		return (false);
	newContact.setDarkestSecret(tmp);
	return (true);
}

int	main(void)
{
	PhoneBook	redBook;
	std::string	cmd;

	while (true)
	{
		std::cout << "Enter a command (ADD / SEARCH / EXIT): ";
		if (!std::getline(std::cin, cmd))
			break ;
		if (cmd == "ADD")
		{
			Contact	newContact;

			if (!fillNewContact(newContact))
				break ;
			redBook.addContact(newContact);
		}
		else if (cmd == "SEARCH")
			redBook.searchPhoneBook();
		else if (cmd == "EXIT")
			break ;
	}
	return (0);
}
