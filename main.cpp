#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

#include "calculator.h"
#include "lang.h"

#ifdef _WIN32
#include <windows.h>
#endif

// 15 digits, so 0.1 + 0.2 shows 0.3
std::string format(double value, bool portuguese) {
    std::ostringstream out;
    out.precision(15);
    out << (value == 0 ? 0 : value);
    std::string text = out.str();
    if (portuguese) std::replace(text.begin(), text.end(), '.', ',');
    return text;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    // the language is saved in config.txt
    std::string saved;
    std::ifstream("config.txt") >> saved;
    bool portuguese = saved == "pt";
    Texts texts = portuguese ? PT : EN;

    std::cout << texts["title"] << "\n" << texts["hint"] << "\n";

    double ans = 0;
    std::vector<std::string> history;
    std::string line;

    while (std::cout << "\n> " && std::getline(std::cin, line)) {
        if (line == "exit") break;

        if (line == "help") {
            std::cout << texts["help"] << "\n";
        } else if (line == "history") {
            if (history.empty()) std::cout << texts["nothing"] << "\n";
            for (const std::string& item : history) std::cout << item << "\n";
        } else if (line == "lang") {
            portuguese = !portuguese;
            texts = portuguese ? PT : EN;
            std::ofstream("config.txt") << (portuguese ? "pt" : "en");
            std::cout << texts["lang"] << "\n";
        } else {
            try {
                ans = calculate(line, ans);
                std::cout << "= " << format(ans, portuguese) << "\n";
                history.push_back(line + " = " + format(ans, portuguese));
            } catch (const CalcError& error) {
                std::cout << texts["error"] << texts[error.key] << "\n";
            }
        }
    }
}
