#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>

class Calculator {
private:
    std::string expression_;

public:
    explicit Calculator(const std::string& expression = "");

    void setExpression(const std::string& expression);
    const std::string& getExpression() const;

    bool isValid() const;
    double calculate() const;
};

#endif
