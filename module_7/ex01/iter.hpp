#ifndef ITER_HPP
# define ITER_HPP
# include <cstddef>

// for a const array, T itself becomes "const int" (for example),
// so one template works for both const and non-const arrays
template <typename T, typename F>
void	iter(T *array, const size_t length, F function)
{
	for (size_t i = 0; i < length; i ++)
		function(array[i]);
}

#endif
