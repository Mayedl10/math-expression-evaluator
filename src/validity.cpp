#include <string>
#include <vector>

#include "parser.hpp"
#include "validity.hpp"



bool isValidExpression(std::vector<Token> tokens) {
    /*
    invalid if:
    1 mismatched () are found
    2 any "invalid" token are found
    3 binary operators are preceeded by a binary operator
    4 binary operators are preceeded by a unary operator
    5 binary operators are followed by a binary operator
    6 binary operator in final or initial position within expression
    7 unary operators are followed by a binary operator
    8 unary operators are followed by a unary operator
    9 unary operator in final position within expression
    */

    int parity = 0;
    for (Token t: tokens) {
        // 1
        if (t.type == TokenType::NT_paren_open) {
            parity++;
        } else if (t.type == TokenType::NT_paren_close) {
            parity--;
        }

        // 2
        if (t.type == TokenType::NT_invalid) {
            return false;
        }
    }

    // 1
    if (parity != 0) {
        return false;
    }

    for (int i = 0; i < tokens.size(); i++) {
        // 6
        if ((i == 0 || i == tokens.size()-1) && tokens[i].type == TokenType::NT_binary_op) {
            return false;

        // 9
        } else if (i == tokens.size()-1 && tokens[i].type == TokenType::NT_unary_op) {
            return false;
        
        } else if (tokens[i].type == TokenType::NT_binary_op) {
            // cases 3-5
            // 3 bin+BIN 5++8
            // 4 una+BIN should never happen but eh
            // 5 BIN+bin 5++8


            if (i != 0) {
                // 3, 4
                if (tokens[i-1].type == TokenType::NT_binary_op || tokens[i-1].type == TokenType::NT_unary_op) {
                    return false;
                }
            }

            if (i != tokens.size() -1) {
                if (tokens[i+1].type == TokenType::NT_binary_op) {
                    return false;
                }
            }
        
        } else if (tokens[i].type == TokenType::NT_unary_op) {
            //case 7-8
            // 7 UNA+bin should never happen but eh
            // 8 UNA+una should never happen but eh

            if (i != tokens.size()-1) {
                if (tokens[i+1].type == TokenType::NT_binary_op || tokens[i+1].type == TokenType::NT_unary_op) {
                    return false;
                }
            }
        }
    }

    return true;
}