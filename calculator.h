#ifndef CALCULATOR_H
#define CALCULATOR_H
#include <vector>
#include "token.h"
#include "stack.h"
#include <cmath> 

class RPNCalculator {
public:
    static double calculate(const std::vector<Token>& rp) {
        Stack<double> stk;

        for (size_t i = 0; i < rp.size(); i++) {
            const Token& token = rp[i];

            if (token.token == TokenType::NUMBER) {
                stk.push(token.num);
            }
            else if (token.token == TokenType::OPERATOR) {
                if (stk.size() < 2) {
                    throw "error";
                }

                double operand2 = stk.top();
                stk.pop();
                double operand1 = stk.top();
                stk.pop();

                double result;
                char op = token.str[0];
                switch (op) {
                case '+': result = operand1 + operand2;
                    break;
                case '-': result = operand1 - operand2;
                    break;
                case '*': result = operand1 * operand2;
                    break;
                case '/':
                    if (operand2 == 0.0) throw "error";
                    result = operand1 / operand2;
                    break;
                case '^':
                    result = std::pow(operand1, operand2);
                    break;
                default: throw "error";
                }

                stk.push(result);
            }
        }

        if (stk.size() != 1) {
            throw "error";
        }

        return stk.top();
    }
};
#endif