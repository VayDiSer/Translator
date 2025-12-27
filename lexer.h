#ifndef LEXER_H
#define LEXER_H
#include <string>
#include "token.h"

class Lexer {
private:
    std::string str;
    size_t pos;

    enum class LexState { START, LNUMBER, COMPLETED, ERROR };
    LexState state;

    bool isSpace(char c) {
        return c == ' ';
    }

    bool isNum(char c) {
        return c >= '0' && c <= '9';
    }

    bool isOperator(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
    }

public:
    Lexer() : pos(0), state(LexState::START) {}

    void setInput(const std::string& input) {
        str = input;
        pos = 0;
        state = LexState::START;
    }

    Token getNextToken() {
        state = LexState::START;
        std::string tokenValue;
        bool wasDot = false;
        bool isNeg = false;
        bool afterDot = false;

        while (pos < str.length() && isSpace(str[pos])) {
            pos++;
        }

        while (state != LexState::COMPLETED && state != LexState::ERROR && pos <= str.length()) {
            char c = (pos < str.length()) ? str[pos] : '\0';

            switch (state) {
            case LexState::START:
                if (c == '\0') {
                    state = LexState::COMPLETED;
                    return Token(TokenType::END, "");
                }
                else if (isNum(c)) {
                    tokenValue += c;
                    pos++;
                    afterDot = true;
                    state = LexState::LNUMBER;
                }
                else if (c == '.' || (c == '-' && (pos == 0 || str[pos - 1] == '(' || isOperator(str[pos - 1])))) {
                    if (c == '.' && pos > 0 && isOperator(str[pos - 1])) {
                        throw "Error";
                    }
                    if (c == '-') {
                        isNeg = true;
                        tokenValue += c;
                        pos++;
                        c = (pos < str.length()) ? str[pos] : '\0';
                    }
                    if (c == '.') {
                        throw "Error";
                    }
                    state = LexState::LNUMBER;
                }
                else if (isOperator(c)) {
                    tokenValue = c;
                    pos++;
                    state = LexState::COMPLETED;
                    return Token(TokenType::OPERATOR, tokenValue);
                }
                else if (c == '(') {
                    tokenValue = c;
                    pos++;
                    state = LexState::COMPLETED;
                    return Token(TokenType::LEFT, tokenValue);
                }
                else if (c == ')') {
                    tokenValue = c;
                    pos++;
                    state = LexState::COMPLETED;
                    return Token(TokenType::RIGHT, tokenValue);
                }
                else {
                    throw "Error";
                }
                break;

            case LexState::LNUMBER:
                if (isNum(c)) {
                    tokenValue += c;
                    pos++;
                    afterDot = true;
                }
                else if (c == '.' && !wasDot) {
                    tokenValue += c;
                    pos++;
                    wasDot = true;
                }
                else {
                    if (!afterDot) {
                        throw "Error";
                    }
                    if (wasDot && tokenValue.back() == '.') {
                        throw "Error";
                    }
                    state = LexState::COMPLETED;
                    return Token(TokenType::NUMBER, tokenValue);
                }
                break;

            case LexState::COMPLETED:
                break;

            case LexState::ERROR:
                throw "Error";
                break;
            }
        }

        throw "Error";
    }

    bool hasMoreTokens() const {
        return pos < str.length();
    }
};
#endif