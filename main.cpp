#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>
#include "translator.h"

int main() {
    Translator calc;

    std::cout << "Calculator (enter 'exit' to quit)" << std::endl;
    std::cout << "Supported operations: + - * / ^ ( )" << std::endl; 
    std::cout << std::endl;

    while (true) {
        std::cout << "> ";

        std::string input;
        std::getline(std::cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }

        if (input.empty()) {
            continue;
        }

        try {
            double result = calc.calculate(input);

            if (std::abs(result) < 1e-15) {
                result = 0.0;
            }

            if (std::abs(result - std::round(result)) < 1e-10) {
                std::cout << "= " << static_cast<long long>(result) << std::endl;
            }
            else {
                std::cout << "= " << std::fixed << std::setprecision(10) << result;

                std::stringstream s;
                s << std::fixed << std::setprecision(10) << result;
                std::string str = s.str();
                str.erase(str.find_last_not_of('0') + 1, std::string::npos);
                if (str.back() == '.') str.pop_back();

                std::cout << "\r= " << str << std::endl;
            }
        }
        catch (const char* mg) {
            std::cout << "Error: " << mg << std::endl;
        }

        std::cout << std::endl;
    }

    return 0;
}