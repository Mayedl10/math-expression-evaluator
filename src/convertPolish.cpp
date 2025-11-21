#include "parser.hpp"
#include <stack>
#include <queue>

std::queue<Token> generateReversePolishNotation(std::vector<Token> tokens) {
    // converts the tokens to reverse polish notation using the shunting yard algorithm
    std::stack<Token> stack = {};
    std::queue<Token> queue = {};

    for (Token t: tokens) {
        switch (t.type) {

        case TokenType::NT_binary_op:
            if (stack.empty()) {
                stack.push(t);
                break;
            }
            if ((stack.top().data.c == '*' || stack.top().data.c == '/') && (t.data.c == '+' || t.data.c == '-')) {
                queue.push(stack.top());
                stack.pop();
                stack.push(t);
            } else {
                stack.push(t);
            }
            break;

        case TokenType::NT_constant:
            queue.push(t);
            break;

        case TokenType::NT_paren_open:
            stack.push(t);
            break;

        case TokenType::NT_paren_close:
            
            while (stack.top().type != NT_paren_open) {
                queue.push(stack.top());
                stack.pop();
            }
            stack.pop();

            break;

        default:
            break;
        }
    }

    while (!stack.empty()) {
        queue.push(stack.top());
        stack.pop();
    }
    
    return queue;
}