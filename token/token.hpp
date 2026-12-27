#ifndef TOKEN_HPP
#define TOKEN_HPP
#include <string>
#include "tokentype.hpp"

// holds properties of tokens (type, lexeme, and line)
class Token {
    private:
        TokenType type; // type of token we identify this to be
        std::string lexeme; // lexeme we read from raw source code
        int line; // line that we find this token on

    public:
        // initialize all private members
        Token(TokenType, std::string, int);

        // prints type, lexeme, and line
        std::string toString();
};

// tokens but for literals (integers, doubles, strings)
// since we need to keep track of the actual value instead of just the lexeme
template <typename T>
class LiteralToken : public Token {
    private:
        T literal; // actual value
    public:
        // initialize all private members PLUS the actual value
        LiteralToken(TokenType, std::string, int, T);
};

template class LiteralToken<int>;
template class LiteralToken<double>;
template class LiteralToken<std::string>;

#endif
