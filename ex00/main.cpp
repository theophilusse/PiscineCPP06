#include "ScalarConverter.hpp"
#include <iostream>

int main()
{
    // Exemples du sujet
    ScalarConverter::convert("0");
    std::cout << std::endl;

    ScalarConverter::convert("nan");
    std::cout << std::endl;

    ScalarConverter::convert("42.0f");
    std::cout << std::endl;

    // Chars
    ScalarConverter::convert("'a'");
    std::cout << std::endl;

    ScalarConverter::convert("'z'");
    std::cout << std::endl;

    // Ints
    ScalarConverter::convert("42");
    std::cout << std::endl;

    ScalarConverter::convert("-42");
    std::cout << std::endl;

    ScalarConverter::convert("2147483647");  // INT_MAX
    std::cout << std::endl;

    ScalarConverter::convert("-2147483648"); // INT_MIN
    std::cout << std::endl;

    // Floats
    ScalarConverter::convert("0.0f");
    std::cout << std::endl;

    ScalarConverter::convert("-4.2f");
    std::cout << std::endl;

    ScalarConverter::convert("+inff");
    std::cout << std::endl;

    ScalarConverter::convert("-inff");
    std::cout << std::endl;

    ScalarConverter::convert("nanf");
    std::cout << std::endl;

    // Doubles
    ScalarConverter::convert("0.0");
    std::cout << std::endl;

    ScalarConverter::convert("-4.2");
    std::cout << std::endl;

    ScalarConverter::convert("+inf");
    std::cout << std::endl;

    ScalarConverter::convert("-inf");
    std::cout << std::endl;

    // Non displayable char
    ScalarConverter::convert("0");
    std::cout << std::endl;

    // Overflow
    ScalarConverter::convert("99999999999999999999");
    std::cout << std::endl;

    return 0;
}
