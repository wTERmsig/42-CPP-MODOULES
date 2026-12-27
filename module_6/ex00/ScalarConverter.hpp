#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP
# include <string>

// everything but convert() is private, so nobody can create an object
class ScalarConverter
{
	private :
		ScalarConverter(void);
		ScalarConverter(const ScalarConverter &other);
		ScalarConverter &operator=(const ScalarConverter &other);
		~ScalarConverter(void);

	public :
		static void convert(const std::string &literal);
};

#endif
