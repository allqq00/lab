#include "Calculator.h"
#include "Stack.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {

int passedTests = 0;
int failedTests = 0;

void check(bool condition, const char* testName) {
    if (condition) {
        ++passedTests;
    } else {
        ++failedTests;
        std::cout << "FAILED: " << testName << std::endl;
    }
}

bool almostEqual(double first, double second) {
    return std::fabs(first - second) < 1e-9;
}

template <typename Exception, typename Function>
bool throwsException(Function function) {
    try {
        function();
    } catch (const Exception&) {
        return true;
    } catch (...) {
        return false;
    }

    return false;
}

void testStack() {
    Stack<int> stack;
    check(stack.empty(), "new stack is empty");
    check(stack.size() == 0, "new stack has size zero");

    stack.push(10);
    stack << 20 << 30;
    check(stack.size() == 3, "push and operator <<");
    check(stack[0] == 10 && stack[1] == 20 && stack[2] == 30,
          "operator[] reads elements");

    stack[0] = 11;
    check(stack[0] == 11, "operator[] changes an element");
    check(stack.top() == 30, "top returns the last element");

    const Stack<int>& constStack = stack;
    check(constStack.top() == 30 && constStack[1] == 20,
          "const access to stack elements");

    int removed = 0;
    stack >> removed;
    check(removed == 30, "operator >> removes the top element");
    check(stack.pop() == 20, "pop returns and removes the top element");
    check(stack.top() == 11, "top after removing two elements");

    Stack<int> copied(stack);
    check(copied == stack, "copy constructor");
    copied.push(40);
    check(!(copied == stack), "operator == detects different stacks");

    Stack<int> assigned;
    assigned << 100 << 200;
    assigned = stack;
    check(assigned == stack, "operator = copies a stack");
    assigned = assigned;
    check(assigned == stack, "self-assignment");

    Stack<int> first;
    first << 1 << 2;
    Stack<int> second;
    second << 1 << 3;
    check(first < second, "operator < compares stack elements");
    check(!(second < first), "operator < returns false in reverse order");
    check(!(first < first), "operator < for equal stacks");

    Stack<int> shorter;
    shorter << 1;
    check(shorter < first, "operator < compares stacks of different sizes");

    stack.clear();
    check(stack.empty() && stack.size() == 0, "clear removes all elements");

    Stack<int> growing;
    for (int i = 0; i < 20; ++i) {
        growing.push(i);
    }
    check(growing.size() == 20 && growing[19] == 19,
          "dynamic array increases its capacity");

    check(throwsException<std::underflow_error>([]() {
        Stack<int> emptyStack;
        emptyStack.pop();
    }), "pop on an empty stack throws an exception");

    check(throwsException<std::underflow_error>([]() {
        Stack<int> emptyStack;
        emptyStack.top();
    }), "top on an empty stack throws an exception");

    check(throwsException<std::underflow_error>([]() {
        Stack<int> emptyStack;
        int value = 0;
        emptyStack >> value;
    }), "operator >> on an empty stack throws an exception");

    check(throwsException<std::out_of_range>([]() {
        Stack<int> oneElement;
        oneElement.push(5);
        (void)oneElement[1];
    }), "operator[] checks the index");
}

void testCalculator() {
    Calculator calculator;
    check(calculator.getExpression().empty(), "default calculator expression");
    check(!calculator.isValid(), "empty expression is invalid");

    calculator.setExpression("(2+6)/(7-5)");
    check(calculator.getExpression() == "(2+6)/(7-5)", "setExpression and getExpression");
    check(calculator.isValid(), "valid expression with parentheses");
    check(almostEqual(calculator.calculate(), 4.0), "calculation with parentheses");

    calculator.setExpression("2 + 3 * 4");
    check(calculator.isValid(), "valid expression with operator priority");
    check(almostEqual(calculator.calculate(), 14.0), "multiplication has priority over addition");

    calculator.setExpression("10 - 3 - 2");
    check(almostEqual(calculator.calculate(), 5.0), "subtraction is evaluated from left to right");

    calculator.setExpression("16 / 4 / 2");
    check(almostEqual(calculator.calculate(), 2.0), "division is evaluated from left to right");

    calculator.setExpression("2 * (3 + (4 - 1))");
    check(almostEqual(calculator.calculate(), 12.0), "nested parentheses");

    calculator.setExpression("-(2 + 3) * 2");
    check(almostEqual(calculator.calculate(), -10.0), "unary minus");

    calculator.setExpression("--2 + +3.5");
    check(almostEqual(calculator.calculate(), 5.5), "repeated unary signs");

    calculator.setExpression(".5 * 8");
    check(almostEqual(calculator.calculate(), 4.0), "decimal number without leading zero");

    calculator.setExpression("5.");
    check(almostEqual(calculator.calculate(), 5.0), "decimal number without digits after the point");

    const char* invalidExpressions[] = {
        "(5+7/2", "3+", "2*(3+)", "2(3+4)", "()", "1..2", "2**3", "1 2", "2+@3", "(2+3))"
    };

    for (std::size_t i = 0;
         i < sizeof(invalidExpressions) / sizeof(invalidExpressions[0]);
         ++i) {
        calculator.setExpression(invalidExpressions[i]);
        check(!calculator.isValid(), "incorrect expression is rejected");
    }

    calculator.setExpression("(5+7/2");
    check(throwsException<std::invalid_argument>([&calculator]() {
        calculator.calculate();
    }), "calculate throws an exception for an incorrect expression");

    calculator.setExpression("2/0");
    check(calculator.isValid(), "division by zero is syntactically valid");
    check(throwsException<std::domain_error>([&calculator]() {
        calculator.calculate();
    }), "division by zero is reported during calculation");
}

}

int main() {
    testStack();
    testCalculator();

    std::cout << "Passed: " << passedTests << std::endl;
    std::cout << "Failed: " << failedTests << std::endl;

    return failedTests == 0 ? 0 : 1;
}
