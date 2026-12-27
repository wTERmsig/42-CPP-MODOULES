#ifndef SPAN_HPP
# define SPAN_HPP
# include <vector>
# include <iterator>
# include <exception>

class Span
{
	private :
		unsigned int _max;
		std::vector<int> _numbers;

	public :
		Span(void);
		Span(unsigned int n);
		Span(const Span &other);
		Span &operator=(const Span &other);
		~Span(void);

		void addNumber(int number);
		unsigned int shortestSpan() const;
		unsigned int longestSpan() const;

		// check the room first, so nothing is added if they don't all fit
		template <typename Iterator>
		void addNumbers(Iterator begin, Iterator end)
		{
			size_t	count = std::distance(begin, end);

			if (count > _max - _numbers.size())
				throw FullException();
			_numbers.insert(_numbers.end(), begin, end);
		}

		class FullException : public std::exception
		{
			public :
				const char *what() const throw();
		};

		class NoSpanException : public std::exception
		{
			public :
				const char *what() const throw();
		};
};

#endif
