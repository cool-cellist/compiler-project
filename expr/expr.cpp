#include "../token/token.hpp"
#include "expr.hpp"

Binary::Binary(std::unique_ptr<Expr> left, Token operation, std::unique_ptr<Expr> right) :
    left(std::move(left)), operation(operation), right(std::move(right)) {}

void Binary::accept(Visitor& visitor) {
    visitor.visitBinary(*this);
}

Token Binary::getToken() {
    return operation;
}

std::vector<std::unique_ptr<Expr>> Binary::getExpr() {
    std::vector<std::unique_ptr<Expr>> exprs;
    exprs.push_back(std::move(left));
    exprs.push_back(std::move(right));
    return exprs;
}



Unary::Unary(Token operation, std::unique_ptr<Expr> right) :
    right(std::move(right)), operation(std::move(operation)) {}

void Unary::accept(Visitor& visitor) {
    visitor.visitUnary(*this);
}    

Token Unary::getToken() {
    return operation;
}

std::vector<std::unique_ptr<Expr>> Unary::getExpr() {
    std::vector<std::unique_ptr<Expr>> exprs;
    exprs.push_back(std::move(right));
    return exprs;
}



Literal::Literal(std::variant<std::monostate, int, double, std::string> value) :
    value(value) {}

void Literal::accept(Visitor& visitor) {
    visitor.visitLiteral(*this);
}

std::variant<std::monostate, int, double, std::string> Literal::getValue() {
    return value;
}



Grouping::Grouping(std::unique_ptr<Expr> expr) :
    expr(std::move(expr)) {}

void Grouping::accept(Visitor& visitor) {
    visitor.visitGrouping(*this);
}

std::vector<std::unique_ptr<Expr>> Grouping::getExpr() {
    std::vector<std::unique_ptr<Expr>> exprs;
    exprs.push_back(std::move(expr));
    return exprs;
}
    
