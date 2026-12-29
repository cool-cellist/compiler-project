#include "token.hpp"
#include "tokentype.hpp"
#include <iostream>

Token::Token(TokenType type, std::string lexeme, int line) {
    this->type = type;
    this->lexeme = lexeme;
    this->line = line;
}

Token::Token(TokenType type, std::string lexeme, int line, V literalValue) {
    this->type = type;
    this->lexeme = lexeme;
    this->line = line;
    this->literalValue = literalValue;
}

std::string Token::toString() {
    return (std::to_string(static_cast<int>(type)) + " " + lexeme + " " + std::to_string(line));
}

TokenType Token::getTokenType() {
    return type;
}

std::string Token::getLexeme() {
    return lexeme;
}

int Token::getLine() {
    return line;
}


V Token::getLiteralValue() {
    return literalValue;
}