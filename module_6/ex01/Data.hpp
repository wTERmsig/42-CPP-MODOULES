#ifndef DATA_HPP
# define DATA_HPP
# include <string>

struct Data
{
	std::string name;
	int age;

	Data(void);
	Data(const std::string &name, int age);
	Data(const Data &other);
	Data &operator=(const Data &other);
	~Data(void);
};

#endif
