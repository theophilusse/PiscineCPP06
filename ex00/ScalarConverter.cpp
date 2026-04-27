#include "ScalarConverter.hpp"

static float toFloat(std::string const& s)
{
    std::stringstream ss(s.substr(0, s.size() - 1)); // retire le 'f'
    float f;
    ss >> f;
    return f;
}

static double toDouble(std::string const& s)
{
    std::stringstream ss(s);
    double d;
    ss >> d;
    return d;
}

void ScalarConverter::convert(std::string const s)
{
	char char_value;
	int int_value;
	float float_value;
	double double_value;

	if (s.size() >= 3 && s[0] == '\'' && s[2] == '\'') // char
	{
		char_value = s[1];
		int_value = (int)char_value;
		float_value = (float)int_value;
		double_value = (double)float_value;	
	}
	else if (s[s.size()-1] == 'f'
		|| s == "+inf" || s == "+inff" || s == "-inf"
		|| s == "-inff" || s == "nan" || s == "nanf") // float
	{
		if (s == "+inf" || s == "+inff")
    			float_value = std::numeric_limits<float>::infinity();
		else if (s == "-inf" || s == "-inff")
    			float_value = -std::numeric_limits<float>::infinity();
		else if (s == "nan" || s == "nanf")
    			float_value = std::numeric_limits<float>::quiet_NaN();
		else
			float_value = toFloat(s);
		double_value = (double)float_value;
		int_value = (int)float_value;
		char_value = (char)int_value; 
	}
	else if (s.find('.') != std::string::npos) // double
	{
		double_value = toDouble(s);
		float_value = (float)double_value;
		int_value = (int)float_value;
		char_value = (char)int_value;
	}
	else // int
	{
		std::stringstream ss(s);
		long long tmp;
		ss >> tmp;
		if (!ss || tmp > std::numeric_limits<int>::max() || tmp < std::numeric_limits<int>::min())
		{
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			std::cout << "float: impossible" << std::endl;
			std::cout << "double: impossible" << std::endl;
			return ;
		}
		int_value = static_cast<int>(tmp);
		char_value = static_cast<char>(int_value);
		float_value = static_cast<float>(int_value);
		double_value = static_cast<double>(int_value);
	}
	if (std::isnan(float_value) || std::isinf(float_value))
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		if (std::isnan(float_value))
		{
        		std::cout << "float: nanf" << std::endl;
			std::cout << "double: nan" << std::endl;
		}
    		else if (std::isinf(float_value) && float_value > 0)
        	{
			std::cout << "float: +inff" << std::endl;
			std::cout << "double: +inf" << std::endl;
    		}
		else if (std::isinf(float_value) && float_value < 0)
		{
        		std::cout << "float: -inff" << std::endl;
			std::cout << "double: -inf" << std::endl;
		}
		return ;
	}
	else
	{
		if (char_value > 31 && char_value < 127)
			std::cout << "char: '"   << char_value << "'" << std::endl;
		else
			std::cout << "char: Non displayable" << std::endl;
		std::cout << "int: "    << int_value << std::endl;
	}
	std::cout << "float: "  << std::fixed << std::setprecision(1) << float_value << "f" << std::endl;
	std::cout << "double: " << std::fixed << std::setprecision(1) << double_value << std::endl;
	std::cout.unsetf(std::ios::fixed);
}
