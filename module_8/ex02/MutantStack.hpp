#ifndef MUTANTSTACK_HPP
# define MUTANTSTACK_HPP
# include <stack>

// std::stack keeps its elements in a protected container named "c" (a deque).
// a child class can reach it, so we just give access to its iterators.
template <typename T>
class MutantStack : public std::stack<T>
{
	public :
		typedef typename std::stack<T>::container_type::iterator iterator;
		typedef typename std::stack<T>::container_type::const_iterator const_iterator;

		MutantStack(void);
		MutantStack(const MutantStack &other);
		MutantStack &operator=(const MutantStack &other);
		~MutantStack(void);

		iterator begin();
		iterator end();
		const_iterator begin() const;
		const_iterator end() const;
};

# include "MutantStack.tpp"

#endif
