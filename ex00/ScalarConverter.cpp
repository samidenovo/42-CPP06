#include "ScalarConverter.hpp"
#include <cctype>             // isprint, isdigit and isalpha in validation and char output
#include <iostream>           // std::cout and std::endl for output
#include <cerrno>             // errno and ERANGE in numeric conversion checks
#include <cmath>              // std::modf in floating-point handlers
#include <cstdlib>            // std::strtod and std::strtol in numeric handlers
#include <iomanip>            // std::setprecision in printFloating
#include <limits>             // std::numeric_limits for bounds and special values
#include <sstream>            // string streams for float parsing and formatting

static bool isValidLiteral(const std::string &literal)
{
    if (literal.empty())
    {
        std::cout << "Error: literal is empty" << std::endl;
        return false;
    }

    // static_cast performs an explicit conversion between numeric types.
    // Here unsigned char makes the value safe for the cctype functions, which
    // require EOF or a value representable as unsigned char. Elsewhere we use
    // static_cast for scalar conversions, checking the destination range first
    // when an out-of-range conversion would be unsafe.
    if (literal.size() == 1 && std::isprint(static_cast<unsigned char>(literal[0])) && !std::isdigit(static_cast<unsigned char>(literal[0])))
        return true;

    int dotCount = 0;
    int charCount = 0;
    int digitCount = 0;
    for (size_t i = 0; i < literal.size(); ++i)
    {
        if (!isdigit(static_cast<unsigned char>(literal[i])) && literal[i] != '.' && literal[i] != '-' && literal[i] != '+' && !isalpha(static_cast<unsigned char>(literal[i])))
        {
            std::cout << "Error: invalid character in literal" << std::endl;
            return false;
        }
        if (isalpha(static_cast<unsigned char>(literal[i])))
            ++charCount;
        if (isdigit(static_cast<unsigned char>(literal[i])))
            ++digitCount;
        if (literal[i] == '.')
            ++dotCount;
        if (literal[i] == '-' && i != 0)
        {
            std::cout << "Error: '-' can only appear at the beginning" << std::endl;
            return false;
        }
        if (literal[i] == '+' && i != 0)
        {
            std::cout << "Error: '+' can only appear at the beginning" << std::endl;
            return false;
        }
    }
    if (dotCount > 1)
    {
        std::cout << "Error: multiple dots in literal" << std::endl;
        return false;
    }
    if (charCount > 1 && !(literal == "nan" || literal == "inf" || literal == "+inf" || literal == "-inf"
            || literal == "nanf" || literal == "inff" || literal == "+inff" || literal == "-inff"))
    {
        std::cout << "Error: invalid literal format" << std::endl;
        return false;
    }
    if (charCount == 1 && (literal[literal.size() - 1] != 'f' || dotCount != 1 || digitCount == 0))
    {
        std::cout << "Error: invalid float literal" << std::endl;
        return false;
    }
    return true;
}

static void printFloating(double value, int precision, bool isFloat)
{
    // Format the value with the requested number of significant digits.
    std::ostringstream  stream;
    stream << std::setprecision(precision) << value;

    // Add ".0" if the formatted value has no decimal point.
    // For scientific notation, insert it before the exponent.
    std::string result = stream.str();
    if (result.find('.') == std::string::npos)
    {
        std::string::size_type exponent = result.find_first_of("eE");
        result.insert(exponent == std::string::npos ? result.size() : exponent, ".0");
    }

    // Print the value and add the "f" suffix for floats.
    std::cout << result;
    if (isFloat)
        std::cout << "f";
    std::cout << std::endl;
}

static void nanHandler(const std::string &literal)
{
    float   f;
    double  d;

    if (literal == "nanf")
    {
        f = std::numeric_limits<float>::quiet_NaN();
        d = static_cast<double>(f);
    }
    else
    {
        d = std::numeric_limits<double>::quiet_NaN();
        f = static_cast<float>(d);
    }

    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: " << f << "f" << std::endl;
    std::cout << "double: " << d << std::endl;
    return;
}

static void infHandler(const std::string &literal)
{
    bool    negative = literal[0] == '-';
    bool    positiveSign = literal[0] == '+';
    bool    isFloat = literal[literal.size() - 1] == 'f';
    float   f;
    double  d;

    if (isFloat)
    {
        f = std::numeric_limits<float>::infinity();
        if (negative)
            f = -f;
        d = static_cast<double>(f);
    }
    else
    {
        d = std::numeric_limits<double>::infinity();
        if (negative)
            d = -d;
        f = static_cast<float>(d);
    }

    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: " << (positiveSign ? "+" : "") << f << "f" << std::endl;
    std::cout << "double: " << (positiveSign ? "+" : "") << d << std::endl;
    return;
}

static void doubleHandler(const std::string &literal)
{
    // Convert the string to double and record where parsing stopped.
    char *end;
    errno = 0;
    double d = std::strtod(literal.c_str(), &end);

    // Reject failed, incomplete, or out-of-range conversions.
    if (end == literal.c_str() || *end != '\0' || (errno == ERANGE && (d == 0.0 || d >= std::numeric_limits<double>::max() || d <= -std::numeric_limits<double>::max())))
    {
        std::cout << "Error: invalid or out-of-range double" << std::endl;
        return;
    }

    // Extract the integer part, truncating toward zero.
    double whole;
    std::modf(d, &whole);

    // Check the char range before casting, then check if it is printable.
    if (whole < std::numeric_limits<char>::min() || whole > std::numeric_limits<char>::max())
        std::cout << "char: impossible" << std::endl;
    else
    {
        char c = static_cast<char>(whole);
        if (std::isprint(static_cast<unsigned char>(c)))
            std::cout << "char: '" << c << "'" << std::endl;
        else
            std::cout << "char: Non displayable" << std::endl;
    }

    // Check the int range before casting.
    if (whole < std::numeric_limits<int>::min() || whole > std::numeric_limits<int>::max())
        std::cout << "int: impossible" << std::endl;
    else
        std::cout << "int: " << static_cast<int>(whole) << std::endl;

    // Check the float range before casting and printing.
    std::cout << "float: ";
    if (d < -std::numeric_limits<float>::max() || d > std::numeric_limits<float>::max())
        std::cout << "impossible" << std::endl;
    else
        printFloating(static_cast<float>(d), std::numeric_limits<float>::digits10, true);

    // Print the original double value.
    std::cout << "double: ";
    printFloating(d, std::numeric_limits<double>::digits10, false);
}

static void floatHandler(const std::string &literal)
{
    // Remove the 'f' suffix and parse the value directly as a float.
    std::string         number = literal.substr(0, literal.size() - 1);
    std::istringstream  input(number);
    float               value;

    input >> std::noskipws >> value;
    if (!input || input.peek() != std::char_traits<char>::eof())
    {
        std::cout << "Error: invalid or out-of-range float" << std::endl;
        return;
    }

    // Extract the integer part for the char and int conversions.
    double whole;
    std::modf(static_cast<double>(value), &whole);

    // Check the char range before casting.
    if (whole < std::numeric_limits<char>::min() || whole > std::numeric_limits<char>::max())
        std::cout << "char: impossible" << std::endl;
    else
    {
        char c = static_cast<char>(whole);
        if (std::isprint(static_cast<unsigned char>(c)))
            std::cout << "char: '" << c << "'" << std::endl;
        else
            std::cout << "char: Non displayable" << std::endl;
    }

    // Check the int range before casting.
    if (whole < std::numeric_limits<int>::min() || whole > std::numeric_limits<int>::max())
        std::cout << "int: impossible" << std::endl;
    else
        std::cout << "int: " << static_cast<int>(whole) << std::endl;

    // Print the original float and its conversion to double.
    std::cout << "float: ";
    printFloating(value, std::numeric_limits<float>::digits10, true);

    std::cout << "double: ";
    printFloating(static_cast<double>(value), std::numeric_limits<double>::digits10, false);
}

static void intHandler(const std::string &literal)
{
    // Parse the entire string as a decimal integer.
    char    *end;
    errno = 0;
    long    parsed = std::strtol(literal.c_str(), &end, 10);

    // Check parsing errors and the int range before casting.
    if (end == literal.c_str() || *end != '\0' || errno == ERANGE || parsed < std::numeric_limits<int>::min() || parsed > std::numeric_limits<int>::max())
    {
        std::cout << "Error: invalid or out-of-range int" << std::endl;
        return;
    }

    int value = static_cast<int>(parsed);

    // Check the char range before casting.
    if (value < std::numeric_limits<char>::min() || value > std::numeric_limits<char>::max())
        std::cout << "char: impossible" << std::endl;
    else
    {
        char c = static_cast<char>(value);
        if (std::isprint(static_cast<unsigned char>(c)))
            std::cout << "char: '" << c << "'" << std::endl;
        else
            std::cout << "char: Non displayable" << std::endl;
    }

    std::cout << "int: " << value << std::endl;
    std::cout << "float: ";
    printFloating(static_cast<float>(value), std::numeric_limits<float>::digits10, true);
    std::cout << "double: ";
    printFloating(static_cast<double>(value), std::numeric_limits<double>::digits10, false);
}

void    ScalarConverter::convert(const std::string &literal)
{
    if (!isValidLiteral(literal))
        return;
    if (literal.size() == 1 && std::isprint(static_cast<unsigned char>(literal[0])) && !std::isdigit(static_cast<unsigned char>(literal[0])))
    {
        char c = literal[0];
        std::cout << "char: '" << c << "'" << std::endl;
        std::cout << "int: " << static_cast<int>(c) << std::endl;
        std::cout << "float: ";
        printFloating(static_cast<float>(c), std::numeric_limits<float>::digits10, true);
        std::cout << "double: ";
        printFloating(static_cast<double>(c), std::numeric_limits<double>::digits10, false);
        return;
    }
    else if (literal == "nan" || literal == "nanf")
    {
        nanHandler(literal);
        return;
    }
    else if (literal == "inf" || literal == "+inf" || literal == "-inf" || literal == "inff" || literal == "+inff" || literal == "-inff")
    {
        infHandler(literal);
        return;
    }
    else if (literal.find('.') != std::string::npos && literal[literal.size() - 1] != 'f')
    {
        doubleHandler(literal);
        return;
    }
    else if (literal.find('.') != std::string::npos && literal[literal.size() - 1] == 'f')
    {
        floatHandler(literal);
        return;
    }
    else
    {
        intHandler(literal);
        return;
    }
}

ScalarConverter::ScalarConverter()
{}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
    (void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
    (void)other;
    return *this;
}

ScalarConverter::~ScalarConverter()
{}
