#include <cmath>
#include <iostream>

#include "calculator.h"
#include "lang.h"

int failed = 0;

void check(bool ok, const std::string& name) {
    if (!ok) failed++;
    std::cout << (ok ? "ok    " : "FAIL  ") << name << "\n";
}

void equals(const std::string& expression, double expected) {
    try {
        check(std::abs(calculate(expression, 10) - expected) < 1e-9, expression);
    } catch (const CalcError& error) {
        check(false, expression + " -> " + error.key);
    }
}

void fails(const std::string& expression, const std::string& key) {
    std::string got = "no error";
    try {
        calculate(expression);
    } catch (const CalcError& error) {
        got = error.key;
    }
    check(got == key, "\"" + expression.substr(0, 20) + "\" gives " + key);
}

int main() {
    equals("2 + 3", 5);
    equals("2 - 5", -3);
    equals("7 / 2", 3.5);
    equals("7 % 4", 3);
    equals("2 + 3 * 4", 14);
    equals("(2 + 3) * 4", 20);
    equals("10 - 4 - 3", 3);
    equals("2 ^ 3 ^ 2", 512);
    equals("-2 ^ 2", -4);
    equals("2 ^ -1", 0.5);
    equals("2 * -3", -6);
    equals("1,5 + 1.5", 3);
    equals("ans * 2", 20);

    fails("", "empty");
    fails("2 +", "syntax");
    fails("2 3", "syntax");
    fails("abc", "syntax");
    fails("1.2.3", "syntax");
    fails("(1 + 2", "parenthesis");
    fails("1 / 0", "zero");
    fails("5 % 0", "zero");
    fails("(-8) ^ 0.5", "undefined");
    fails("10 ^ 400", "big");
    fails(std::string(100000, '('), "long");

    // both languages need the same texts
    check(EN.size() == PT.size(), "same number of texts");
    for (const auto& text : EN) check(PT.count(text.first) == 1, "PT has " + text.first);

    std::cout << "\n" << failed << " failed\n";
    return failed;
}
