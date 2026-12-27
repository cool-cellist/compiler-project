#ifndef EXPR_HPP
#define EXPR_HPP
#include "../token/token.hpp"
#include <memory>
#include <vector>
#include <variant>

class Binary;
class Unary;
class Grouping;
class Literal;

// Abstract class for operations on expressions
class Visitor {
    public:
        void virtual visitBinary(Binary& binary) = 0;
        void virtual visitUnary(Unary& unary) = 0;
        void virtual visitGrouping(Grouping& group) = 0;
        void virtual visitLiteral(Literal& group) = 0;
};

// Abstract class for accepting Visitor objs
class Expr {
    public:
        void virtual accept(Visitor& visitor) = 0;
};

// Binary expressions in the form left-operation-right
class Binary : public Expr { 
    Token operation;
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;

    public: 
        // initializes the components to this expr object
        Binary(std::unique_ptr<Expr>, Token, std::unique_ptr<Expr>);

        // returns the operation as a Token
        Token getToken();

        // returns the expression(s) as a vector
        std::vector<std::unique_ptr<Expr>> getExpr();

        // accepts a visitor and calls their visit method to perform an operation on this expression
        void accept(Visitor& visitor) override;
};

class Unary : public Expr {
    std::unique_ptr<Expr> right;
    Token operation;

    public:
        // initializes the components to this expr object
        Unary(Token, std::unique_ptr<Expr>);

        // returns the operation as a Token
        Token getToken();

        // returns the expression(s) as a vector
        std::vector<std::unique_ptr<Expr>> getExpr();

        // accepts a visitor and calls their visit method to perform an operation on this expression
        void accept(Visitor& visitor) override;
};

class Literal : public Expr {
    std::variant<std::monostate, int, double, std::string> value;
                                                                              
    public:
        // initializes the components to this expr object
        Literal(std::variant<std::monostate, int, double, std::string> value);

        // returns the expression(s) as a vector
        std::variant<std::monostate, int, double, std::string> getValue();

        // accepts a visitor and calls their visit method to perform an operation on this expression
        void accept(Visitor& visitor) override;
};

class Grouping : public Expr {
    std::unique_ptr<Expr> expr;

    public:
        // initializes the components to this expr object
        Grouping(std::unique_ptr<Expr> expr);

        // returns the expression(s) as a vector
        std::vector<std::unique_ptr<Expr>> getExpr();

        // accepts a visitor and calls their visit method to perform an operation on this expression
        void accept(Visitor& visitor) override;
};

#endif
