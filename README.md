# math-expression-evaluator
evaluates simple math expressions.

supports +-*/()
floating point numbers use .
, is ignored and can be used as a separator

example usage with the given main.cpp: `./main "-1000.125*(8--4)"`

`evaluateExpr.hpp` provides two functions, `evaluateExpression` and `evaluateExpressionVerbose`, both take a `std::string` and return a `double`.
