#include "Calculator.h"

#include <exception>
#include <iostream>
#include <string>

int main() {
    std::string expression;

    std::cout << "Enter an arithmetic expression: ";
    std::getline(std::cin, expression);

    Calculator calculator(expression);

    if (!calculator.isValid()) {
        std::cout << "Incorrect expression." << std::endl;
        return 1;
    }

    try {
        std::cout << "Result: " << calculator.calculate() << std::endl;
    } catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}
