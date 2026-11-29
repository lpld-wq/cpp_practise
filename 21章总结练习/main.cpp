#include <iostream>

class Average
{
private:
	std::int32_t m_total{ 0 };
	int m_numbers{ 0 };

public:
	Average()
	{
	}

	friend std::ostream& operator<<(std::ostream& ostr, const Average& average)
	{
		if (average.m_numbers == 0)
		{
			ostr << 0;
			return ostr;
		}

		ostr << static_cast<double>(average.m_total) / average.m_numbers;
		return ostr;
	}

	Average& operator+=(std::int32_t num)
	{
		m_total += num;
		++m_numbers;

		return *this;
	}
};



int main()
{
	Average avg{};
	std::cout << avg << '\n';

	avg += 4;
	std::cout << avg << '\n'; // 4 / 1 = 4

	avg += 8;
	std::cout << avg << '\n'; // (4 + 8) / 2 = 6

	avg += 24;
	std::cout << avg << '\n'; // (4 + 8 + 24) / 3 = 12

	avg += -10;
	std::cout << avg << '\n'; // (4 + 8 + 24 - 10) / 4 = 6.5

	(avg += 6) += 10; // 两次调用链式相连
	std::cout << avg << '\n'; // (4 + 8 + 24 - 10 + 6 + 10) / 6 = 7

	Average copy{ avg };
	std::cout << copy << '\n';

	return 0;
}