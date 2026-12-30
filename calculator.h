#pragma once
#include <string>

// thrown when the expression is wrong, "key" is the message in lang.h
struct CalcError {
    std::string key;
};

double calculate(const std::string& expression, double ans = 0);
