#include <queue>
#include <stack>
#include "parser.hpp"
#include "evaluatePolish.hpp"


/*
#include <iostream>

void printTokenQueue(std::queue<Token> q) {
    while (!q.empty()) {
        if (q.front().type == TokenType::NT_constant) {
            std::cout << q.front().data.d << " ";
        } else {
            std::cout << q.front().data.c << " ";
        }
        q.pop();
    }
    std::cout << std::endl;
}
*/

double evaluateReversePolishExpression(std::queue<Token> queue) {
    // printTokenQueue(queue);
    std::stack<double> stack = {};
    double d1 = 0;
    double d2 = 0;

    while (!queue.empty()) {
        if (queue.front().type == TokenType::NT_constant) {
            stack.push(queue.front().data.d);
            queue.pop();
        } else {
            d2 = stack.top();
            stack.pop();
            d1 = stack.top();
            stack.pop();

            switch (queue.front().data.c)
            {
            case '+':
                d1 += d2;
                break;
            
            case '-':
                d1 -= d2;
                break;
            
            case '*':
                d1 *= d2;
                break;
            
            case '/':
                d1 /= d2;
                break;
            
            default:
                break;
            }

            stack.push(d1);
            queue.pop();

        }
    }

    return stack.top();
}