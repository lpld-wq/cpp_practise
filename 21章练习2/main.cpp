#include <iostream>
#include <cassert>

class IntArray
{
private:
	int m_length{};
	int* m_array{ nullptr };

public:
	explicit IntArray(int length)
		:m_length{ length }
	{
		assert(length > 0 && "IntArray length should be a positive integer");

		m_array = new int[static_cast<std::size_t>(m_length)] {};
	}

	IntArray(const IntArray& array)
		:m_length{array.m_length}
	{
		m_array = new int[static_cast<std::size_t>(m_length)] {};

		for (int i = 0; i < array.m_length; i++)
		{
			m_array[i] = array.m_array[i];
		}
	}

	~IntArray()
	{
		delete[] m_array;
	}

	friend std::ostream& operator<<(std::ostream& out, const IntArray& array)
	{
		for (int i{ 0 }; i < array.m_length; i++)
		{
			out << array.m_array[i] << " ";
		}
		return out;
	}

	int& operator[] (const int index)
	{
		assert(index >= 0);
		assert(index < m_length);
		return m_array[index];
	}

	IntArray& operator= (const IntArray& array)
	{
		if (this == &array)
		{
			return *this;
		}

		delete[] m_array;

		m_length = array.m_length;

		m_array = new int[static_cast<std::size_t>(m_length)] {};

		for (int i = 0; i < array.m_length; i++)
		{
			m_array[i] = array.m_array[i];
		}

		return *this;
	}
};

IntArray fillArray()
{
	IntArray a(5);

	a[0] = 5;
	a[1] = 8;
	a[2] = 2;
	a[3] = 3;
	a[4] = 6;

	return a;
}

int main()
{
	IntArray a{ fillArray() };

	std::cout << a << '\n';

	auto& ref{ a }; // 这里使用引用是为了避免编译器对自赋值报错
	a = ref;

	IntArray b(1);
	b = a;

	a[4] = 7;

	std::cout << b << '\n';

	return 0;
}