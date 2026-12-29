#include "astprinter.hpp"

std::string AstPrinter::parenthesize(std::string name, std::vector<std::unique_ptr<Expr>> exprs) {
    std::string output = "(" + name; // add current string value of this first expression

    // go through list of expressions
    for (auto& expr : exprs) {
        output += " ";
        expr->accept(*this); // add it to the output / traverse downwards then build upwards
        output += result;
    }

    output += ")";

    result = "";

    return output;
}

std::string AstPrinter::print(std::unique_ptr<Expr>& expr) {
    expr->accept(*this);
    return result;
}

void AstPrinter::visitBinary(Binary& expr) {
    result = parenthesize(expr.getToken().getLexeme(), expr.getExpr());
}

void AstPrinter::visitUnary(Unary& expr) {
    result = parenthesize(expr.getToken().getLexeme(), expr.getExpr());
}

void AstPrinter::visitGrouping(Grouping& expr) {
    result = parenthesize("group", expr.getExpr());
}

void AstPrinter::visitLiteral(Literal& expr) {
    // const auto& v makes the lambda a template
    // std::visit runs a function with the value of expr.getValue()
    result = std::visit([](const auto& v) -> std::string { // lambda function that returns a string
        using T = std::decay_t<decltype(v)>; // decltype uses v's declared type; decay_t removes const and &
        if constexpr(std::is_same_v<T, std::monostate> || std::is_same_v<T, std::nullptr_t>) {
            return "nil"; // returns nil if, at compile time, v turns out to be monostate
        } else if constexpr(std::is_same_v<T, std::string>) {
            return v; // return v if, at compile time, v turns out to be a string
        } else if constexpr(std::is_same_v<T, int> || std::is_same_v<T, double>) {
            return std::to_string(v); // if it turns out to be an integer or double
        } else {
            return (v ? "true" : "false");
        }
    }, expr.getValue());
}

