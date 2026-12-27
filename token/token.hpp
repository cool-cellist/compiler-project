#ifndef TOKEN_HPP
#define TOKEN_HPP
#include <variant>
#include <string>
#include "tokentype.hpp"

// holds properties of tokens (type, lexeme, and line)
class Token {
    private:
        TokenType type; // type of token we identify this to be
        std::string lexeme; // lexeme we read from raw source code
        int line; // line that we find this token on
        std::variant<std::monostate, int, double, std::string> literalValue;

    public:
        // initialize all private members
        Token(TokenType, std::string, int);
        Token(TokenType, std::string, int, std::variant<std::monostate, int, double, std::string>);

        // prints type, lexeme, and line
        std::string toString();

        TokenType getTokenType(); // returns this token's TokenType
        std::string getLexeme(); // returns this token's raw lexeme
        int getLine(); // returns this token's line in the source code

        // if this is a literal token, return the literal value.
        // otherwise, return std::monostate
        std::variant<std::monostate, int, double, std::string> getLiteralValue();
};

#endif
