#include <string>
#include <stack>
#include <iostream>
#include <vector>
#include <iomanip>
#include <queue>

#include "evaluateExpr.hpp"

int main(int argc, char **argv) {

    std::cout << std::setprecision(20);

    // permitted binary operations: +-*/
    // permitted unary operations: -
    // , is ignored, . is comma

    if (argc < 2) {
        std::cout << "no expression given" << std::endl;
        return 1;
    }

    std::string expr = argv[1]; // get expression

    evaluateExpressionVerbose(expr);

    return 0;

}