#ifndef PMERGEME_HPP
# define PMERGEME_HPP
# include <cstddef>
# include <vector>
# include <deque>

class PmergeMe
{
	private :
		std::vector<int> _vector;
		std::deque<int> _deque;

		int parseNumber(const char *str) const;

		void sortVector(std::vector<size_t> &indexes) const;
		void insertVector(std::vector<size_t> &chain, size_t limit, size_t index) const;

		void sortDeque(std::deque<size_t> &indexes) const;
		void insertDeque(std::deque<size_t> &chain, size_t limit, size_t index) const;

	public :
		PmergeMe(void);
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe(void);

		void runVector(int argc, char **argv);
		void runDeque(int argc, char **argv);
		const std::vector<int> &getVector() const;
		const std::deque<int> &getDeque() const;
};

#endif
