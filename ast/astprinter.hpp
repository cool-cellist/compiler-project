#ifndef ASTPRINTER_HPP
#define ASTPRINTER_HPP

#include "../expr/expr.hpp"
#include <vector>
#include <memory>
#include <variant>
#include <string>
#include <type_traits>

// Visitor subclass that prints ASTs from parsing
class AstPrinter : public Visitor {
    private:
        // parenthesizes expressions
        std::string parenthesize(std::string, std::vector<std::unique_ptr<Expr>>);

        // holds the resulting strings
        std::string result;

    public:
        std::string print(std::unique_ptr<Expr>& expr); // prints the AST
        void visitBinary(Binary& expr); // stores the expression as a string in 'result'
        void visitGrouping(Grouping& expr); // stores the expression as a string in 'result'
        void visitLiteral(Literal& expr); // stores the expression as a string in 'result'
        void visitUnary(Unary& expr); // stores the expression as a string in 'result'
};

#endif
