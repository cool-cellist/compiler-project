#ifndef PARSER_HPP
#define PARSER_HPP
#include "../token/token.hpp"
#include "../token/tokentype.hpp"
#include "../expr/expr.hpp"
#include <vector>
#include <memory>
#include <iostream>

class Parser {
    std::vector<Token> tokens;
    int current;
    bool errorFlag = false;

    std::unique_ptr<Expr> expression();         // expression   -> equality
    std::unique_ptr<Expr> equality();           // equality     -> comparison ( ( "!=" | "==" ) comparison )*
    std::unique_ptr<Expr> comparison();         // comparison   -> term ( ( ">" | ">=" | "<" | "<=" ) term )*
    std::unique_ptr<Expr> term();               // term         -> factor ( ( "-" | "+" ) factor )*
    std::unique_ptr<Expr> factor();             // factor       -> unary ( ( "/" | "*" ) unary )*
    std::unique_ptr<Expr> unary();              // unary        -> ( "!" | "-" ) unary | primary
    std::unique_ptr<Expr> primary();            // primary      -> NUMBER | STRING | "true" | "false" | "nil" | "(" expression ")" ;

    void report(int line, std::string where, std::string message);
    void synchronize();

    bool match(std::vector<TokenType> types); // return match w/ any of the given types + consumes
    bool check(TokenType type); // returns match + consumes
    Token advance(); // return + consume current
    bool isAtEnd(); // returns true if no more tokens to parse
    Token peek(); // returns currrent
    Token previous(); // returns most recently consumed token
    Token consume(TokenType, std::string); // returns next Token if match + consumes

    class ParseError : public std::runtime_error {
        public:
            // allows us to use runtime's constructor
            using std::runtime_error::runtime_error;
    };

    // 
    ParseError error(Token token, std::string message);

    public:
        Parser(std::vector<Token> tokens);
        std::unique_ptr<Expr> parse();
};

#endif