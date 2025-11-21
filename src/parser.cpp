#include "parser.hpp"

std::vector<Token> generateTokens(std::string expr) {
    std::vector<Token> ret = {};

    Token tempTok;

    std::string tempStr;

    for (int i = 0; i < expr.length(); i++) {

        tempStr = "";
        tempTok = {
            0,
            TokenType::NT_invalid
        };

        // detect invalid characters
        // aka anything other than: ()*+,-./0123456789
        if (expr[i] > '9' || expr[i] < '(') {
            tempTok.data.c = expr[i];
            tempTok.type = TokenType::NT_invalid;
            ret.push_back(tempTok);
        }

        // detect operations
        if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') {
            tempTok.data.c = expr[i];
            tempTok.type = TokenType::NT_binary_op;

            // if not after a number, - is unary
            // this if statement is needed because you cant check expr[i-1] if i == 0
            if (expr[i] == '-' && i != 0) {
                if (expr[i-1] > '9' || expr[i-1] < '0') {
                    tempTok.type = TokenType::NT_unary_op;
                }
            // if i == 0, it has to be unary
            } else if (expr[i] == '-' && i == 0) {
                tempTok.type = TokenType::NT_unary_op;
            }

            ret.push_back(tempTok);
        }

        // ignore ,s
        if (expr[i] == ',') {
            continue;
        }

        if (expr[i] == '(') {
            tempTok.data.c = '(';
            tempTok.type = TokenType::NT_paren_open;
            ret.push_back(tempTok);
        }

        if (expr[i] == ')') {
            tempTok.data.c = ')';
            tempTok.type = TokenType::NT_paren_close;
            ret.push_back(tempTok);
        }

        // check for numbers (aka a string that contains 0-9 and .,)
        // numbers always start with a digit
        if (expr[i] >= '0' && expr[i] <= '9') {
            while (i < expr.size() && ((expr[i] >= '0' && expr[i] <= '9') || expr[i] == ',' || expr[i] == '.')) {
                if (expr[i] == ',') {
                    i++;
                    continue;
                }
                
                tempStr += expr[i];
                i++;
            }

            tempTok.data.d = std::stod(tempStr);
            tempTok.type = TokenType::NT_constant;
            ret.push_back(tempTok);

            i--;
        }

    }

    return ret;
}