#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include <string>
# include "Contact.hpp"

class PhoneBook
{
	private:
		static const int	_capacity = 8;

		Contact	_contact[_capacity];
		int		_next;
		int		_count;

		static std::string	_truncate(const std::string &str);
		void	_header(void) const;
		void	_headerItem(void) const;
		void	_individualDisplay(int index) const;

	public:
		PhoneBook(void);
		~PhoneBook(void);

		void	addContact(const Contact &newContact);
		void	searchPhoneBook(void) const;
};

#endif
