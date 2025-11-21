#include <vector>
#include <string>

#include "parser.hpp"
#include "resolveUnary.hpp"

void resolveUnaryOperations(std::vector<Token> &tokens) {
    for (int i = 0; i < tokens.size()-1; i++) {
        if (tokens[i].type == TokenType::NT_unary_op && tokens[i].data.c == '-' && tokens[i+1].type == TokenType::NT_constant) {
            tokens[i].type = TokenType::NT_ignore;
            tokens[i+1].data.d *= -1;
        }
    }
}