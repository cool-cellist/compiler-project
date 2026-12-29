#include "parser.hpp"

Parser::Parser(std::vector<Token> tokens) : tokens(tokens) {
    current = 0; // initializes current token index to avoid garbage values
}

std::unique_ptr<Expr> Parser::parse() {
    try {
        return expression(); // start recursion process
    } catch (ParseError error) {
        return nullptr; // if we encounter an error then just return nullptr for now
    }
}

std::unique_ptr<Expr> Parser::expression() {
    return equality(); // top of the hierarchy; basically groups everything together
    // we simply return the second highest in this grammar thingy to encompass everything else
}

std::unique_ptr<Expr> Parser::equality() {
    std::unique_ptr<Expr> expr = comparison();  // get the result of the strata below this one
                                                // -> COMPARISON <- ( ( "!=" | "==" ) comparison )*

    // comparison ( ( "!=" | "==" ) comparison ) -> * <-
    while (match({TokenType::EQUAL_EQUAL, TokenType::NOT_EQUAL})) {
        Token operation = previous(); // comparison ( -> ( "!=" | "==" ) <- comparison )*
        std::unique_ptr<Expr> right = comparison(); // comparison ( ( "!=" | "==" ) -> COMPARISON <- )*
        expr = std::make_unique<Binary>(std::move(expr), operation, std::move(right)); // -> comparison ( ( "!=" | "==" ) comparison )* <-
    }

    // return the whole thing
    return expr;
}

std::unique_ptr<Expr> Parser::comparison() {
    std::unique_ptr<Expr> expr = term();

    using tt = TokenType;
    while (match({tt::GREATER, tt::GREATER_EQUAL, tt::LESS, tt::LESS_EQUAL})) {
        Token operation = previous();
        std::unique_ptr<Expr> right = term();
        expr = std::make_unique<Binary>(std::move(expr), operation, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::term() {
    std::unique_ptr<Expr> expr = factor();

    while (match({TokenType::MINUS, TokenType::PLUS})) {
        Token operation = previous();
        std::unique_ptr<Expr> right = factor();
        expr = std::make_unique<Binary>(std::move(expr), operation, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::factor() {
    std::unique_ptr<Expr> expr = unary();
    while (match({TokenType::MINUS, TokenType::PLUS})) {
        Token operation = previous();
        std::unique_ptr<Expr> right = unary();
        expr = std::make_unique<Binary>(std::move(expr), operation, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::unary() {
    if (match({TokenType::NOT, TokenType::MINUS})) {
        Token operation = previous();
        std::unique_ptr<Unary> right = std::make_unique<Unary>(operation, std::move(unary()));
        return std::make_unique<Unary>(operation, std::move(right));
    }

    return primary();
}

std::unique_ptr<Expr> Parser::primary() {
    if (match({TokenType::FALSE})) {
        return std::make_unique<Literal>(false);
    } else if (match({TokenType::TRUE})) {
        return std::make_unique<Literal>(true);
    } else if (match({TokenType::NIL})) {
        return std::make_unique<Literal>(nullptr);
    }

    if (match({TokenType::INTEGER, TokenType::DOUBLE, TokenType::STRING})) {
        return std::make_unique<Literal>(previous().getLiteralValue());
    }

    if (match({TokenType::LEFT_PAREN})) {
        std::unique_ptr<Expr> expr = expression();
        consume(TokenType::RIGHT_PAREN, "Expected ')' after expression.");
        return std::make_unique<Grouping>(std::move(expr));
    }

    // if no literal or expression is found
    throw error(peek(), "Expect expression");
}

Parser::ParseError Parser::error(Token token, std::string message) {
    if (token.getTokenType() == TokenType::END_OF_FILE) {
        report(token.getLine(), " at end" , message);
    } else {
        report(token.getLine(), " at '" + token.getLexeme() + "'",  message);
    }
    ParseError pe = ParseError("Expect expression");
    return pe;
}

void Parser::report(int line, std::string where, std::string message) {
    std::cout << "[line " + std::to_string(line) + "] Error" + where + ": " + message << "\n";
}


void Parser::synchronize() {
    advance(); // consume invalid token

    // keep moving to the end until we hit a valid token
    // reduces cascading errrors
    while (!isAtEnd()) {
        if (previous().getTokenType() == TokenType::SEMICOLON) return;

        switch (peek().getTokenType()) {
            case TokenType::CLASS:
            case TokenType::FUN:
            case TokenType::VAR:
            case TokenType::FOR:
            case TokenType::IF:
            case TokenType::WHILE:
            case TokenType::PRINT:
            case TokenType::RETURN:
                return;
        }

        advance();
    }
}

bool Parser::match(std::vector<TokenType> types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }

    return false;
}

bool Parser::check(TokenType type) {
    if (isAtEnd()) return false;
    return peek().getTokenType() == type;
}

Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

bool Parser::isAtEnd() {
    return peek().getTokenType() == TokenType::END_OF_FILE;
}

Token Parser::peek() {
    return tokens[current];
}

Token Parser::previous() {
    return tokens[current-1];
}

Token Parser::consume(TokenType type, std::string message) {
    // returns an error if the token doesnt match what we expect
    if (check(type)) return advance();
    throw error(peek(), message);
}