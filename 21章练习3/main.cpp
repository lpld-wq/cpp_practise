#include <cassert>
#include <iostream>

class FixedPoint2
{
private:
	std::int16_t m_base{};//整数部
	std::int8_t m_decimal{};//小数部

public:
	FixedPoint2(std::int16_t base = 0, std::int8_t decimal = 0)
		:m_base{ base }, m_decimal{ decimal }
	{
		if (m_base < 0 || m_decimal < 0)
		{
			if (m_base > 0)
			{
				m_base = -m_base;
			}
			if (m_decimal > 0)
			{
				m_decimal = -m_decimal;
			}
		}

		m_base += m_decimal / 100;
		m_decimal = m_decimal % 100;
	}

	explicit operator double() const
	{
		return m_base + (static_cast<double>(m_decimal) / 100);
	}

	friend bool testDecimal(const FixedPoint2& fp);
};

std::ostream& operator<<(std::ostream& out, const FixedPoint2& fp)
{
	out << static_cast<double>(fp);
	return out;
}

bool testDecimal(const FixedPoint2& fp)
{
	if (fp.m_base >= 0)
		return fp.m_decimal >= 0 && fp.m_decimal < 100;
	else
		return fp.m_decimal <= 0 && fp.m_decimal > -100;
}

int main()
{
	FixedPoint2 a{ 1, 104 };
	std::cout << a << '\n';
	std::cout << static_cast<double>(a) << '\n';
	assert(static_cast<double>(a) == 2.04);
	assert(testDecimal(a));

	FixedPoint2 b{ 1, -104 };
	assert(static_cast<double>(b) == -2.04);
	assert(testDecimal(b));

	FixedPoint2 c{ -1, 104 };
	assert(static_cast<double>(c) == -2.04);
	assert(testDecimal(c));

	FixedPoint2 d{ -1, -104 };
	assert(static_cast<double>(d) == -2.04);
	assert(testDecimal(d));

	return 0;
}
