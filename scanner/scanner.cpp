#include "scanner.hpp"
#include <iostream>

// constructor

Scanner::Scanner(std::string source) {
    this->source = source;
    start = 0;
    current = start;
    line = 1;
}


// Scanning lexemes / outputting tokens

std::vector<std::unique_ptr<Token>>& Scanner::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }

    tokens.push_back(std::make_unique<Token>(TokenType::END_OF_FILE, "", line));

    return tokens;
}

void Scanner::scanToken() {
    char c = advance();

    switch (c) {
        case '(': addToken(TokenType::LEFT_PAREN); break;
        case ')': addToken(TokenType::RIGHT_PAREN); break;
        case '{': addToken(TokenType::LEFT_BRACE); break;
        case '}': addToken(TokenType::RIGHT_BRACE); break;
        case ',': addToken(TokenType::COMMA); break;
        case '.': addToken(TokenType::DOT); break;
        case '-': addToken(TokenType::MINUS); break;
        case '+': addToken(TokenType::PLUS); break;
        case ';': addToken(TokenType::SEMICOLON); break;
        case '*': addToken(TokenType::STAR); break;

        case '!': addToken(match('=') ? TokenType::NOT_EQUAL : TokenType::NOT); break;
        case '=' : addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
        case '<': addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS); break;
        case '>': addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;

        case '/':
            if (match('/')) {
                // comment goes until the end of the line
                while (peek() != '\n' && !isAtEnd()) advance();
            } else {
                addToken(TokenType::SLASH);
            }
        break;

        case ' ':
        case '\r':
        case '\t':
            // ignore whitespace
            break;

        case '\n':
            line++;
            break;

        case '"' : string(); break;

        default:
            if (isDigit(c)) {
                number();
            } else if (isAlpha(c)) {
                identifier();
            } else {
                error(line, "Unexpected character.");
            }
            hadError = true;
    break;
    }
}

void Scanner::addToken(TokenType type) {
    std::string lexeme = source.substr(start, current-start);
    tokens.push_back(std::make_unique<Token>(type, lexeme, line));
}

template <typename T>
void Scanner::addToken(TokenType type, T literal) {
    std::string lexeme = source.substr(start, current-start);
    tokens.push_back(std::make_unique<LiteralToken<T>>(type, lexeme, line, literal));
}



/* status checkers / updaters */

bool Scanner::isAtEnd() {
    return current >= source.length();
}

void Scanner::error(int line, std::string message) {
    report(line, "", message);
}

void Scanner::report(int line, std::string where, std::string message) {
    std::cout << "[line " + std::to_string(line) + "] Error" + where + ": " + message << "\n";
    hadError = true;
}



/* lookaheads */

char Scanner::advance() {
    if (isAtEnd()) return 0;
    return source[current++];
}

bool Scanner::match(char expected) {
    if (isAtEnd() || source[current++] != expected) return false;
    return true;
}

char Scanner::peek() {
    if (isAtEnd()) return 0;
    return source[current];
}


char Scanner::peekNext() {
    if (source.size() <= current + 1) return 0;
    return source[current+1];
}

bool Scanner::isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool Scanner::isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c == '_');
}

bool Scanner::isAlphaNumeric(char c) {
    return isAlpha(c) | isDigit(c);
}



/* literals */

void Scanner::number() {
    bool isDecimal = false;

    // keep scanning until we hit a nondigit
    while (isDigit(peek())) advance();

    // if we hit a nondigit, check if we're actually reading a decimal number
    if (peek() == '.' && isDigit(peekNext())) {
        advance();
        isDecimal = true;
        while(isDigit(peek())) advance();
    }

    // add this number as a token
    std::string lexeme = source.substr(start, current-start);
    if (isDecimal) {
        addToken(TokenType::DOUBLE, std::stod(lexeme));
    } else {
        addToken(TokenType::INTEGER, std::stoi(lexeme));
    }
}

void Scanner::string() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') line++;
        advance();
    }

    if (isAtEnd()) {
        error(line, "Unterminated string.");
    }

    advance();

    std::string value = source.substr(start+1, current-start-1);
    addToken(TokenType::STRING, value);
}

void Scanner::identifier() {
    while (isAlphaNumeric(peek())) advance();

    std::string text = source.substr(start, current-start);
    if (keywords.find(text) != keywords.end()) {
        addToken(keywords[text]);
    } else {
        addToken(TokenType::IDENTIFIER);
    }
}

std::unordered_map<std::string, TokenType> Scanner::keywords = {
    {"and",    TokenType::AND},
    {"class",  TokenType::CLASS},
    {"else",   TokenType::ELSE},
    {"false",  TokenType::FALSE},
    {"for",    TokenType::FOR},
    {"fun",    TokenType::FUN},
    {"if",     TokenType::IF},
    {"nil",    TokenType::NIL},
    {"or",     TokenType::OR},
    {"print",  TokenType::PRINT},
    {"return", TokenType::RETURN},
    {"super",  TokenType::SUPER},
    {"this",   TokenType::THIS},
    {"true",   TokenType::TRUE},
    {"var",    TokenType::VAR},
    {"while",  TokenType::WHILE},
};
