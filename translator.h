#ifndef TRANSLATOR_H
#define TRANSLATOR_H
#include <string>
#include <vector>
#include "token.h"
#include "lexer.h"
#include "calculator.h"

class Translator {
private:
    Lexer lexer;
    Token currToken;

    int priority(char c) {
        if (c == '+' || c == '-') return 1;
        if (c == '*' || c == '/') return 2;
        if (c == '^') return 3;
        return 0;
    }

    std::vector<Token> parseToRPN() { 
        std::vector<Token> rpn; 
        Stack<Token> operators;

        enum class SyntState { OPERAND, STOPERATOR, STCOMPLETE, STERROR };
        SyntState state = SyntState::OPERAND;

        currToken = lexer.getNextToken();

        while (state != SyntState::STCOMPLETE && state != SyntState::STERROR) {
            switch (state) {
            case SyntState::OPERAND:
                if (currToken.token == TokenType::NUMBER) {
                    rpn.push_back(currToken);
                    state = SyntState::STOPERATOR;
                    currToken = lexer.getNextToken();
                }
                else if (currToken.token == TokenType::LEFT) {
                    operators.push(currToken);
                    state = SyntState::OPERAND;
                    currToken = lexer.getNextToken();
                }
                else if (currToken.token == TokenType::END) {
                    throw "Error";
                }
                else {
                    throw "Error";
                }
                break;

            case SyntState::STOPERATOR:
                if (currToken.token == TokenType::OPERATOR) {
                    char currOper = currToken.str[0];

                    if (currOper == '^') {
                        while (!operators.empty() && operators.top().token == TokenType::OPERATOR) {
                            char topOper = operators.top().str[0];
                            if (priority(topOper) > priority(currOper)) {
                                rpn.push_back(operators.top());
                                operators.pop();
                            }
                            else {
                                break;
                            }
                        }
                    }
                    else {
                        while (!operators.empty() && operators.top().token == TokenType::OPERATOR) {
                            char topOper = operators.top().str[0];
                            if (priority(topOper) >= priority(currOper)) {
                                rpn.push_back(operators.top());
                                operators.pop();
                            }
                            else {
                                break;
                            }
                        }
                    }

                    operators.push(currToken);
                    state = SyntState::OPERAND;
                    currToken = lexer.getNextToken();
                }
                else if (currToken.token == TokenType::RIGHT) {
                    bool foundLeftParen = false;
                    while (!operators.empty()) {
                        Token top = operators.top();
                        operators.pop();

                        if (top.token == TokenType::LEFT) {
                            foundLeftParen = true;
                            break;
                        }
                        else {
                            rpn.push_back(top);
                        }
                    }

                    if (!foundLeftParen) {
                        throw "Error";
                    }
                    state = SyntState::STOPERATOR;
                    currToken = lexer.getNextToken();
                }
                else if (currToken.token == TokenType::END) {
                    while (!operators.empty()) {
                        Token top = operators.top();
                        operators.pop();

                        if (top.token == TokenType::LEFT) {
                            throw "Error";
                        }
                        rpn.push_back(top);
                    }
                    state = SyntState::STCOMPLETE;
                }
                else {
                    throw "Error";
                }
                break;

            case SyntState::STCOMPLETE:
                break;

            case SyntState::STERROR:
                throw "Error";
                break;
            }
        }

        return rpn;
    }

public:
    Translator() {}

    double calculate(const std::string& express) {
        lexer.setInput(express);
        std::vector<Token> rpn = parseToRPN();
        return RPNCalculator::calculate(rpn);
    }
};
#endif