#ifndef PARSER_HPP
#define PARSER_HPP

#include <vector>
#include <string>

enum TokenType : unsigned char {
    NT_invalid,
    NT_constant,
    NT_unary_op,
    NT_binary_op,
    NT_paren_open,
    NT_paren_close,
    NT_ignore
};

union TokenData {
    char c;
    double d;
};

struct Token {
    TokenData data;
    TokenType type;
};

std::vector<Token> generateTokens(std::string expr);


#endif