#ifndef EASYFIND_HPP
# define EASYFIND_HPP
# include <algorithm>
# include <stdexcept>

// returns an iterator to the first occurrence, throws if there is none
// ("typename" tells the compiler that T::iterator is a type)
template <typename T>
typename T::iterator	easyfind(T &container, int value)
{
	typename T::iterator	it = std::find(container.begin(), container.end(), value);

	if (it == container.end())
		throw std::runtime_error("value not found");
	return (it);
}

// same thing for a const container
template <typename T>
typename T::const_iterator	easyfind(const T &container, int value)
{
	typename T::const_iterator	it = std::find(container.begin(), container.end(), value);

	if (it == container.end())
		throw std::runtime_error("value not found");
	return (it);
}

#endif
