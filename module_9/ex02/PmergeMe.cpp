#include "PmergeMe.hpp"
#include <algorithm>
#include <climits>
#include <stdexcept>

// Ford-Johnson (merge-insertion) sort: sort with as few comparisons as possible.
//
// we sort INDEXES, not the numbers themselves. a number can appear twice but
// an index can't, so each loser always finds its own winner again after step 2.
//
// why groups 3, 5, 11, 21, 43... (Jacobsthal numbers)?
// a loser only has to be searched before its winner. in this order that part
// has at most 3, 7, 15, 31... elements (2^k - 1), which is the best size for a
// binary search: 7 elements need 3 comparisons, but 8 already need 4.

PmergeMe::PmergeMe(void)
{
}

PmergeMe::PmergeMe(const PmergeMe &other) : _vector(other._vector), _deque(other._deque)
{
}

PmergeMe	&PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		this->_vector = other._vector;
		this->_deque = other._deque;
	}
	return (*this);
}

PmergeMe::~PmergeMe(void)
{
}

const std::vector<int>	&PmergeMe::getVector() const
{
	return (_vector);
}

const std::deque<int>	&PmergeMe::getDeque() const
{
	return (_deque);
}

// only digits, from 1 to INT_MAX
int	PmergeMe::parseNumber(const char *str) const
{
	long	number = 0;

	for (int i = 0; str[i] != '\0'; i ++)
	{
		if (str[i] < '0' || str[i] > '9')
			throw std::runtime_error("not a positive integer");
		number = number * 10 + (str[i] - '0');
		if (number > INT_MAX)
			throw std::runtime_error("number too big");
	}
	if (number == 0)
		throw std::runtime_error("not a positive integer");
	return (static_cast<int>(number));
}

// ---------- vector

// binary search inside chain[0 .. limit - 1], then insert
void	PmergeMe::insertVector(std::vector<size_t> &chain, size_t limit, size_t index) const
{
	size_t	low = 0;
	size_t	high = limit;

	if (high > chain.size())
		high = chain.size();
	while (low < high)
	{
		size_t	middle = (low + high) / 2;

		if (_vector[index] < _vector[chain[middle]])
			high = middle;
		else
			low = middle + 1;
	}
	chain.insert(chain.begin() + low, index);
}

void	PmergeMe::sortVector(std::vector<size_t> &indexes) const
{
	if (indexes.size() < 2)
		return ;

	// 1. compare two by two, and remember the loser of each winner
	std::vector<size_t>	winners;
	std::vector<size_t>	loserOf(_vector.size());

	for (size_t i = 0; i + 1 < indexes.size(); i += 2)
	{
		size_t	big = indexes[i];
		size_t	small = indexes[i + 1];

		if (_vector[big] < _vector[small])
			std::swap(big, small);
		winners.push_back(big);
		loserOf[big] = small;
	}

	// 2. sort the winners with the same algorithm
	sortVector(winners);

	// 3. list the losers in the order of their winners (+ the one without a pair)
	std::vector<size_t>	losers;

	for (size_t i = 0; i < winners.size(); i ++)
		losers.push_back(loserOf[winners[i]]);
	if (indexes.size() % 2 == 1)
		losers.push_back(indexes[indexes.size() - 1]);

	// 4. the first loser is smaller than the first winner: no comparison needed
	std::vector<size_t>	chain(winners);

	chain.insert(chain.begin(), losers[0]);

	// 5. insert the others by groups: 3 2, 5 4, 11 10 ... 6, 21 20 ... 12, ...
	size_t	done = 1;
	size_t	previous = 1;
	size_t	group = 3;
	size_t	limit = 3;

	while (done < losers.size())
	{
		size_t	last = group;

		if (last > losers.size())
			last = losers.size();
		for (size_t i = last; i > done; i --)
			insertVector(chain, limit, losers[i - 1]);
		done = last;

		size_t	next = group + 2 * previous;
		previous = group;
		group = next;
		limit = limit * 2 + 1;
	}
	indexes = chain;
}

void	PmergeMe::runVector(int argc, char **argv)
{
	std::vector<size_t>	indexes;
	std::vector<int>		sorted;

	this->_vector.clear();
	for (int i = 1; i < argc; i ++)
	{
		this->_vector.push_back(parseNumber(argv[i]));
		indexes.push_back(i - 1);
	}
	sortVector(indexes);
	for (size_t i = 0; i < indexes.size(); i ++)
		sorted.push_back(_vector[indexes[i]]);
	this->_vector = sorted;
}

// ---------- deque

// binary search inside chain[0 .. limit - 1], then insert
void	PmergeMe::insertDeque(std::deque<size_t> &chain, size_t limit, size_t index) const
{
	size_t	low = 0;
	size_t	high = limit;

	if (high > chain.size())
		high = chain.size();
	while (low < high)
	{
		size_t	middle = (low + high) / 2;

		if (_deque[index] < _deque[chain[middle]])
			high = middle;
		else
			low = middle + 1;
	}
	chain.insert(chain.begin() + low, index);
}

void	PmergeMe::sortDeque(std::deque<size_t> &indexes) const
{
	if (indexes.size() < 2)
		return ;

	// 1. compare two by two, and remember the loser of each winner
	std::deque<size_t>	winners;
	std::deque<size_t>	loserOf(_deque.size());

	for (size_t i = 0; i + 1 < indexes.size(); i += 2)
	{
		size_t	big = indexes[i];
		size_t	small = indexes[i + 1];

		if (_deque[big] < _deque[small])
			std::swap(big, small);
		winners.push_back(big);
		loserOf[big] = small;
	}

	// 2. sort the winners with the same algorithm
	sortDeque(winners);

	// 3. list the losers in the order of their winners (+ the one without a pair)
	std::deque<size_t>	losers;

	for (size_t i = 0; i < winners.size(); i ++)
		losers.push_back(loserOf[winners[i]]);
	if (indexes.size() % 2 == 1)
		losers.push_back(indexes[indexes.size() - 1]);

	// 4. the first loser is smaller than the first winner: no comparison needed
	std::deque<size_t>	chain(winners);

	chain.insert(chain.begin(), losers[0]);

	// 5. insert the others by groups: 3 2, 5 4, 11 10 ... 6, 21 20 ... 12, ...
	size_t	done = 1;
	size_t	previous = 1;
	size_t	group = 3;
	size_t	limit = 3;

	while (done < losers.size())
	{
		size_t	last = group;

		if (last > losers.size())
			last = losers.size();
		for (size_t i = last; i > done; i --)
			insertDeque(chain, limit, losers[i - 1]);
		done = last;

		size_t	next = group + 2 * previous;
		previous = group;
		group = next;
		limit = limit * 2 + 1;
	}
	indexes = chain;
}

void	PmergeMe::runDeque(int argc, char **argv)
{
	std::deque<size_t>	indexes;
	std::deque<int>		sorted;

	this->_deque.clear();
	for (int i = 1; i < argc; i ++)
	{
		this->_deque.push_back(parseNumber(argv[i]));
		indexes.push_back(i - 1);
	}
	sortDeque(indexes);
	for (size_t i = 0; i < indexes.size(); i ++)
		sorted.push_back(_deque[indexes[i]]);
	this->_deque = sorted;
}
