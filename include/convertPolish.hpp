#ifndef CONVERTPOLISH_HPP
#define CONVERTPOLISH_HPP

#include <queue>

#include "parser.hpp"

std::queue<Token> generateReversePolishNotation(std::vector<Token> tokens);

#endif