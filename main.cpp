#include "scanner\scanner.hpp"
#include "token\token.hpp"
#include "expr\expr.hpp"
#include "ast\astprinter.hpp"
#include "parser\parser.hpp"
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

    Parser parser(tokens);
    std::unique_ptr<Expr> expr = parser.parse();

    AstPrinter printer;
    std::cout << printer.print(expr) << "\ndone.";
}