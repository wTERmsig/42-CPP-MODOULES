#ifndef RPN_HPP
# define RPN_HPP
# include <string>
# include <stack>
# include <list>

// std::stack uses a deque inside by default. we ask for a list instead,
// so the deque is still free to use in ex02
class RPN
{
	private :
		std::stack<int, std::list<int> > _stack;

		void applyOperator(char op);

	public :
		RPN(void);
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN(void);

		int calculate(const std::string &expression);
};

#endif
