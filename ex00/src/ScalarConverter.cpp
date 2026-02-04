#include "ScalarConverter.hpp"
#include <iostream>
#include <cctype>
#include <cstdlib>   // strtol, strtof, strtod
#include <limits>    // numeric_limits
#include <cmath>     // isnan, isinf
#include <iomanip>   // fixed, setprecision

namespace {
enum LiteralType {
    TYPE_CHAR,
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_PSEUDO_FLOAT,
    TYPE_PSEUDO_DOUBLE,
    TYPE_INVALID
};
}

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter &) {}
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &) { return *this; }
ScalarConverter::~ScalarConverter() {}

namespace {
bool isCharLiteral(const std::string &s) {
    return (s.size() == 1 && !std::isdigit(static_cast<unsigned char>(s[0])));
}

bool isIntLiteral(const std::string &s) {
    if (s.empty())
        return false;

    size_t i = 0;

    if (s[i] == '+' || s[i] == '-')
        i++;

    if (i == s.size())
        return false;

    for (; i < s.size(); i++) {
        if (!std::isdigit(s[i]))
            return false;
    }
    return true;
}

bool isFloatLiteral(const std::string &s) {
    if (s.empty())
        return false;

    size_t i = 0;

    if (s[i] == '+' || s[i] == '-')
        i++;

    // need at least one digit before '.'
    if (i >= s.size() || !std::isdigit(static_cast<unsigned char>(s[i])))
        return false;

    while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i])))
        i++;

    // must have '.'
    if (i >= s.size() || s[i] != '.')
        return false;
    i++;

    // need at least one digit after '.'
    if (i >= s.size() || !std::isdigit(static_cast<unsigned char>(s[i])))
        return false;

    while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i])))
        i++;

    // must end with 'f' and nothing after
    if (i != s.size() - 1 || s[i] != 'f')
        return false;

    return true;
}

bool isDoubleLiteral(const std::string &s) {
    if (s.empty())
        return false;

    size_t i = 0;

    if (s[i] == '+' || s[i] == '-')
        i++;

    if (i >= s.size() || !std::isdigit(static_cast<unsigned char>(s[i])))
        return false;

    while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i])))
        i++;

    if (i >= s.size() || s[i] != '.')
        return false;
    i++;

    if (i >= s.size() || !std::isdigit(static_cast<unsigned char>(s[i])))
        return false;

    while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i])))
        i++;

    // must end exactly here (no trailing 'f' or anything)
    return (i == s.size());
}

bool isPseudoFloat(const std::string &s) {
    return (s == "nanf" || s == "+inff" || s == "-inff");
}

bool isPseudoDouble(const std::string &s) {
    return (s == "nan" || s == "+inf" || s == "-inf");
}


LiteralType detectType(const std::string &s) {
    if (isCharLiteral(s))
        return TYPE_CHAR;
    if (isPseudoFloat(s))
        return TYPE_PSEUDO_FLOAT;
    if (isPseudoDouble(s))
        return TYPE_PSEUDO_DOUBLE;
    if (isIntLiteral(s))
        return TYPE_INT;
    if (isFloatLiteral(s))
        return TYPE_FLOAT;
    if (isDoubleLiteral(s))
        return TYPE_DOUBLE;
    return TYPE_INVALID;
}
}

void ScalarConverter::convert(std::string const &literal) {
    LiteralType type = detectType(literal);

    double d = 0.0;

    // 1) получить d (как универсальную базу)
    if (type == TYPE_CHAR) {
        d = static_cast<double>(literal[0]);
    }
    else if (type == TYPE_INT) {
        // можно сразу strtol, но проверка overflow будет позже через double диапазон
        long l = std::strtol(literal.c_str(), NULL, 10);
        d = static_cast<double>(l);
    }
    else if (type == TYPE_FLOAT) {
        float f = std::strtof(literal.c_str(), NULL);
        d = static_cast<double>(f);
    }
    else if (type == TYPE_DOUBLE) {
        d = std::strtod(literal.c_str(), NULL);
    }
    else if (type == TYPE_PSEUDO_FLOAT || type == TYPE_PSEUDO_DOUBLE) {
        if (literal[0] == '-') d = -std::numeric_limits<double>::infinity();
        else if (literal[0] == '+') d =  std::numeric_limits<double>::infinity();
        else d = std::numeric_limits<double>::quiet_NaN(); // nan / nanf
    }
    else {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
        std::cout << "float: impossible\n";
        std::cout << "double: impossible\n";
        return;
    }

    // 2) печать char
    std::cout << "char: ";
    if (std::isnan(d) || std::isinf(d) || d < 0 || d > 127) {
        std::cout << "impossible\n";
    } else {
        char c = static_cast<char>(d);
        if (c < 32 || c == 127)
            std::cout << "Non displayable\n";
        else
            std::cout << "'" << c << "'\n";
    }

    // 3) печать int
    std::cout << "int: ";
    if (std::isnan(d) || std::isinf(d) ||
        d < static_cast<double>(std::numeric_limits<int>::min()) ||
        d > static_cast<double>(std::numeric_limits<int>::max())) {
        std::cout << "impossible\n";
    } else {
        int i = static_cast<int>(d);
        std::cout << i << "\n";
    }

    // 4) печать float/double
    std::cout << std::fixed << std::setprecision(1);

    std::cout << "float: ";
    float f = static_cast<float>(d);
    if (std::isnan(f))
        std::cout << "nanf\n";
    else if (std::isinf(f))
        std::cout << (f < 0 ? "-inff\n" : "+inff\n");
    else
        std::cout << f << "f\n";

    std::cout << "double: ";
    if (std::isnan(d))
        std::cout << "nan\n";
    else if (std::isinf(d))
        std::cout << (d < 0 ? "-inf\n" : "+inf\n");
    else
        std::cout << d << "\n";
}
