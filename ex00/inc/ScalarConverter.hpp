#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <string>

enum LiteralType {
    TYPE_CHAR,
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_PSEUDO_FLOAT,
    TYPE_PSEUDO_DOUBLE,
    TYPE_INVALID
};

class ScalarConverter {
private:
    ScalarConverter();
    ScalarConverter(const ScalarConverter &);
    ScalarConverter &operator=(const ScalarConverter &);
    ~ScalarConverter();

    static LiteralType detectType(const std::string &s);
    static bool isCharLiteral(const std::string &s);
    static bool isIntLiteral(const std::string &s);
    static bool isFloatLiteral(const std::string &s);
    static bool isDoubleLiteral(const std::string &s);
    static bool isPseudoFloat(const std::string &s);
    static bool isPseudoDouble(const std::string &s);
public:
    static void convert(std::string const &literal);
};

#endif