#ifndef SCANNER_HPP
#define SCANNER_HPP

#include <vector>
#include <string>
#include <unordered_map>
#include <memory>
#include <variant>
#include "../token/tokentype.hpp"
#include "../token/token.hpp"

// class to scan lexemes and get tokens
class Scanner {
    private:
        std::string source; // string that holds the text of the given file
        std::vector<Token> tokens; // list of tokens we vomit out after eating lexemes
        int start, current, line; //  keep track of location
        bool hadError; // error flag

        // token manipulation methods

        void scanToken(); // uses switch statement to determine lexemes' token types
        void addToken(TokenType); // adds token to stack
        void addToken(TokenType, std::variant<std::monostate, int, double, std::string>); // adds literal token to stack

        // status checkers / updaters
        
        bool isAtEnd();
        void error(int, std::string);
        void report(int, std::string, std::string);

        // lookaheads
        // current == current unconsumed character

        char advance(); // return + consume current
        bool match(char); // return match + consume current
        char peek(); // return current
        char peekNext(); // return the char after current
        bool isDigit(char); // checks if the char is 0 - 9
        bool isAlpha(char); // checks if the char is a - Z or _
        bool isAlphaNumeric(char); // uses isDigit and isAlpha

        // literals

        void string(); // scans using quotation marks as endpoints
        void number(); // scans for integer or double
        void identifier(); // scans for variable name or reserved word via maximal munch

    public: 
        // initializes source, token, location status, and error status
        Scanner(std::string);

        // read lexemes, vomit tokens
        std::vector<Token> scanTokens();

        // hashmap for reserved keywords; O(1) lookup
        static std::unordered_map<std::string, TokenType> keywords;
};

#endif
