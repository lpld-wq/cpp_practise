#include <iostream>
#include <cassert>


class MyString
{
private:
    std::string m_string{};

public:
    MyString(std::string_view string = {})
        :m_string{ string }
    {
    }

    MyString operator()(int start, int length)
    {
        assert(start >= 0);
        assert(start + length <= static_cast<int>(m_string.length()) && "MyString::operator(int, int): Substring is out of range");

        return std::string_view{ m_string }.substr(
            static_cast<std::string_view::size_type>(start),
            static_cast<std::string_view::size_type>(length)
            );
    }

    friend std::ostream& operator<<(std::ostream& out, const MyString& s)
    {
        out << s.m_string;

        return out;
    }
};


int main()
{
    MyString s{ "Hello, world!" };
    std::cout << s(7, 5) << '\n'; // 从下标 7 开始返回 5 个字符

    return 0;
}