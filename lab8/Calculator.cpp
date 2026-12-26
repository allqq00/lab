#include "Calculator.h"
#include "Stack.h"

#include <cctype>
#include <cmath>
#include <exception>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Token {
    bool isNumber;
    double number;
    char operation;

    explicit Token(double value)
        : isNumber(true), number(value), operation('\0') {}

    explicit Token(char op)
        : isNumber(false), number(0.0), operation(op) {}
};

int priority(char operation) {
    if (operation == '~' || operation == '!') {
        return 3;
    }
    if (operation == '*' || operation == '/') {
        return 2;
    }
    if (operation == '+' || operation == '-') {
        return 1;
    }
    return 0;
}

bool isUnary(char operation) {
    return operation == '~' || operation == '!';
}

bool makePostfix(const std::string& expression, std::vector<Token>& output) {
    Stack<char> operations;
    bool expectingOperand = true;
    bool hasToken = false;
    std::size_t i = 0;

    output.clear();

    while (i < expression.size()) {
        unsigned char current = static_cast<unsigned char>(expression[i]);

        if (std::isspace(current)) {
            ++i;
            continue;
        }

        if (std::isdigit(current) || expression[i] == '.') {
            if (!expectingOperand) {
                return false;
            }

            std::size_t start = i;
            bool hasDigit = false;
            bool hasPoint = false;

            while (i < expression.size()) {
                unsigned char symbol = static_cast<unsigned char>(expression[i]);
                if (std::isdigit(symbol)) {
                    hasDigit = true;
                    ++i;
                } else if (expression[i] == '.') {
                    if (hasPoint) {
                        return false;
                    }
                    hasPoint = true;
                    ++i;
                } else {
                    break;
                }
            }

            if (!hasDigit) {
                return false;
            }

            try {
                std::size_t parsedLength = 0;
                double value = std::stod(expression.substr(start, i - start), &parsedLength);
                if (parsedLength != i - start || !std::isfinite(value)) {
                    return false;
                }
                output.push_back(Token(value));
            } catch (const std::exception&) {
                return false;
            }

            expectingOperand = false;
            hasToken = true;
            continue;
        }

        char symbol = expression[i];

        if (symbol == '(') {
            if (!expectingOperand) {
                return false;
            }
            operations.push(symbol);
            expectingOperand = true;
            hasToken = true;
            ++i;
            continue;
        }

        if (symbol == ')') {
            if (expectingOperand) {
                return false;
            }

            bool openingBracketFound = false;
            while (!operations.empty()) {
                char operation = operations.pop();
                if (operation == '(') {
                    openingBracketFound = true;
                    break;
                }
                output.push_back(Token(operation));
            }

            if (!openingBracketFound) {
                return false;
            }

            expectingOperand = false;
            ++i;
            continue;
        }

        if (symbol == '+' || symbol == '-' || symbol == '*' || symbol == '/') {
            char currentOperation;

            if (expectingOperand) {
                if (symbol != '+' && symbol != '-') {
                    return false;
                }
                currentOperation = (symbol == '-') ? '~' : '!';
            } else {
                currentOperation = symbol;
            }

            bool rightAssociative = isUnary(currentOperation);

            while (!operations.empty() && operations.top() != '(') {
                char topOperation = operations.top();
                bool shouldPop = priority(topOperation) > priority(currentOperation) ||
                    (priority(topOperation) == priority(currentOperation) && !rightAssociative);

                if (!shouldPop) {
                    break;
                }

                output.push_back(Token(operations.pop()));
            }

            operations.push(currentOperation);
            expectingOperand = true;
            hasToken = true;
            ++i;
            continue;
        }

        return false;
    }

    if (!hasToken || expectingOperand) {
        return false;
    }

    while (!operations.empty()) {
        char operation = operations.pop();
        if (operation == '(') {
            return false;
        }
        output.push_back(Token(operation));
    }

    return true;
}

}

Calculator::Calculator(const std::string& expression)
    : expression_(expression) {}

void Calculator::setExpression(const std::string& expression) {
    expression_ = expression;
}

const std::string& Calculator::getExpression() const {
    return expression_;
}

bool Calculator::isValid() const {
    std::vector<Token> postfix;
    return makePostfix(expression_, postfix);
}

double Calculator::calculate() const {
    std::vector<Token> postfix;
    if (!makePostfix(expression_, postfix)) {
        throw std::invalid_argument("Incorrect mathematical expression");
    }

    Stack<double> values;

    for (std::size_t i = 0; i < postfix.size(); ++i) {
        const Token& token = postfix[i];

        if (token.isNumber) {
            values.push(token.number);
            continue;
        }

        char operation = token.operation;

        if (isUnary(operation)) {
            if (values.size() < 1) {
                throw std::invalid_argument("Incorrect mathematical expression");
            }

            double value = values.pop();
            if (operation == '~') {
                value = -value;
            }
            values.push(value);
            continue;
        }

        if (values.size() < 2) {
            throw std::invalid_argument("Incorrect mathematical expression");
        }

        double right = values.pop();
        double left = values.pop();
        double result = 0.0;

        switch (operation) {
        case '+':
            result = left + right;
            break;
        case '-':
            result = left - right;
            break;
        case '*':
            result = left * right;
            break;
        case '/':
            if (right == 0.0) {
                throw std::domain_error("Division by zero");
            }
            result = left / right;
            break;
        default:
            throw std::invalid_argument("Unknown operation");
        }

        values.push(result);
    }

    if (values.size() != 1) {
        throw std::invalid_argument("Incorrect mathematical expression");
    }

    return values.pop();
}
