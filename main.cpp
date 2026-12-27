#include "scanner\scanner.hpp"
#include "token\token.hpp"
#include "expr\expr.hpp"
#include "ast\astprinter.hpp"
#include <fstream>
#include <vector>
#include <iostream>
#include <memory>

using namespace std;

int main() {
    string source = "test/test.jb";

    ifstream fileReader(source);
    if (!fileReader) {
        cerr << "Error opening file.\n";
        return -1;
    }

    string text = "";
    string line = "";

    while (getline(fileReader, line)) {
        text += line;
        text += "\n";
    }

    Scanner myScanner(text);
    auto tokens = myScanner.scanTokens();

    for (auto& token : tokens) {
        cout << token.toString() << "\n";
    }

    std::unique_ptr<Expr> expression = std::make_unique<Binary>(
        std::make_unique<Unary>(
            Token(TokenType::MINUS, "-", 0),
            std::make_unique<Literal>(123)
        ),
        Token(TokenType::STAR, "*", 0),
        std::make_unique<Grouping>(
            std::make_unique<Literal>(45.67)
        )
    );

    AstPrinter printer;
    std::cout << printer.print(expression) << "\ndone.";
}