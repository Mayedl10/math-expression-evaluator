#include <string>
#include <stack>
#include <iostream>
#include <vector>
#include <iomanip>
#include <queue>

#include "parser.hpp"
#include "validity.hpp"
#include "resolveUnary.hpp" 
#include "convertPolish.hpp"
#include "evaluatePolish.hpp"

void printTokens(std::vector<Token>& tokens) {
    for (int i = 0; i < tokens.size(); i++) {
        std::cout << i << "\tType: " << (int)(tokens[i].type);

        if (tokens[i].type == TokenType::NT_constant) {
            std::cout << "\t\tdata(d): " << tokens[i].data.d;
        } else if (tokens[i].type == TokenType::NT_ignore) {
            std::cout << "\t\tdata(c): " << tokens[i].data.c << " (resolved)";
        } else {
            std::cout << "\t\tdata(c): " << tokens[i].data.c;
        }

        std::cout << std::endl;
    }
}

void printExpr(std::vector<Token>& tokens) {
    for (Token t: tokens) {
        if (t.type == TokenType::NT_constant) {
            std::cout << t.data.d << " "; 
        } else if (t.type == TokenType::NT_ignore) {
            // uh do nothing? i didnt plan this through
        } else {
            std::cout << t.data.c << " "; 
        }
    }
    std::cout << std::endl;
}

double evaluateExpression(std::string expr) {
    double result = 0;

    std::vector<Token> tokens = generateTokens(expr); // generate tokens
    bool isValid = isValidExpression(tokens); // check validity

    if (isValid) {
        resolveUnaryOperations(tokens); // resolve unary operators
        std::queue<Token> revPol = generateReversePolishNotation(tokens); // generate RPN
        result = evaluateReversePolishExpression(revPol); // evaluate RPN
    } else {
        std::cout << "invalid expression:\n\"" << expr << "\"" << std::endl;
    }

    return result;
}

double evaluateExpressionVerbose(std::string expr) {
    double result = 0;

    std::vector<Token> tokens = generateTokens(expr); // generate tokens
    bool isValid = isValidExpression(tokens); // check validity

    if (isValid) {
        resolveUnaryOperations(tokens); // resolve unary operators
        std::queue<Token> revPol = generateReversePolishNotation(tokens); // generate RPN
        result = evaluateReversePolishExpression(revPol); // evaluate RPN
    } else {
        std::cout << "invalid expression:\n\"" << expr << "\"" << std::endl;
    }

    printTokens(tokens);
    printExpr(tokens);
    std::cout << "Result: " << result << std::endl;

    return result;
}