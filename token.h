#ifndef TOKEN_H
#define TOKEN_H
#include <string>
#include <cmath>  

enum class TokenType {
    NUMBER,
    OPERATOR,
    LEFT,
    RIGHT,
    END
};

struct Token {
    TokenType token;
    std::string str;
    double num;

    Token() : token(TokenType::END), str(""), num(0.0) {}

    Token(TokenType token, const std::string& str = "") : token(token), str(str), num(0.0) {
        if (token == TokenType::NUMBER) {
            num = 0.0;
            bool neg = false;
            bool dot = false;
            double stepp = 0.1;
            size_t i = 0;

            if (str[i] == '-') {
                neg = true;
                i = 1;
            }

            for (; i < str.length(); i++) {
                char ch = str[i];
                if (ch == '.') {
                    dot = true;
                    continue;
                }

                if (ch >= '0' && ch <= '9') {
                    if (!dot) {
                        num = num * 10.0 + (ch - '0');
                    }
                    else {
                        num += (ch - '0') * stepp;
                        stepp *= 0.1;
                    }
                }
            }
            if (neg) {
                num = -num;
            }
        }
    }
};
#endif