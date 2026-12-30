#include "calculator.h"

#include <cmath>
#include <stdexcept>

// Each function handles one level of precedence and calls the next one:
// sum -> product -> sign -> power -> number
class Parser {
public:
    Parser(const std::string& text, double ans) : text(text), ans(ans) {}

    double run() {
        if (peek() == '\0') throw CalcError{"empty"};
        double result = sum();
        if (peek() != '\0') throw CalcError{"syntax"};
        return result;
    }

private:
    std::string text;
    double ans;
    size_t pos = 0;
    int depth = 0;

    // next character, skipping spaces
    char peek() {
        while (pos < text.size() && (text[pos] == ' ' || text[pos] == '\t' || text[pos] == '\r')) pos++;
        return pos < text.size() ? text[pos] : '\0';
    }

    double sum() {
        double value = product();
        while (peek() == '+' || peek() == '-') {
            char op = text[pos++];
            double right = product();
            value = check(op == '+' ? value + right : value - right);
        }
        return value;
    }

    double product() {
        double value = sign();
        while (peek() == '*' || peek() == '/' || peek() == '%') {
            char op = text[pos++];
            double right = sign();
            if (op != '*' && right == 0) throw CalcError{"zero"};
            if (op == '*') value *= right;
            if (op == '/') value /= right;
            if (op == '%') value = std::fmod(value, right);
            check(value);
        }
        return value;
    }

    double sign() {
        // without a limit, something like "((((..." could crash the program
        if (++depth > 200) throw CalcError{"long"};
        double value;
        if (peek() == '-') {
            pos++;
            value = -sign();
        } else if (peek() == '+') {
            pos++;
            value = sign();
        } else {
            value = power();
        }
        depth--;
        return value;
    }

    double power() {
        double base = number();
        if (peek() != '^') return base;
        pos++;
        double exponent = sign();  // so 2^3^2 is 2^(3^2)
        if (base == 0 && exponent < 0) throw CalcError{"zero"};
        return check(std::pow(base, exponent));
    }

    double number() {
        char c = peek();
        if (c == '(') {
            pos++;
            double value = sum();
            if (peek() != ')') throw CalcError{"parenthesis"};
            pos++;
            return value;
        }
        if (text.compare(pos, 3, "ans") == 0) {
            pos += 3;
            return ans;
        }

        std::string digits;
        int dots = 0;
        while (pos < text.size() && (isDigit(text[pos]) || text[pos] == '.' || text[pos] == ',')) {
            if (!isDigit(text[pos])) dots++;
            digits += isDigit(text[pos]) ? text[pos] : '.';
            pos++;
        }
        if (digits.empty() || digits == "." || dots > 1) throw CalcError{"syntax"};
        try {
            return std::stod(digits);
        } catch (const std::out_of_range&) {
            throw CalcError{"big"};
        }
    }

    static bool isDigit(char c) { return c >= '0' && c <= '9'; }

    static double check(double value) {
        if (std::isnan(value)) throw CalcError{"undefined"};
        if (std::isinf(value)) throw CalcError{"big"};
        return value;
    }
};

double calculate(const std::string& expression, double ans) {
    return Parser(expression, ans).run();
}
