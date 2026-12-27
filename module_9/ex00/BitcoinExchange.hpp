#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP
# include <string>
# include <map>

class BitcoinExchange
{
	private :
		std::map<std::string, double> _rates;

		bool isValidDate(const std::string &date) const;
		bool isNumber(const std::string &str) const;
		void processLine(const std::string &line) const;

	public :
		BitcoinExchange(void);
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange(void);

		bool loadDatabase(const std::string &filename);
		bool processInput(const std::string &filename) const;
};

#endif
