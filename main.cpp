#include "scanner.hpp"
#include "token.hpp"
#include <fstream>
#include <vector>
#include <iostream>

using namespace std;

int main() {
    string source = "test.jb";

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
    auto& tokens = myScanner.scanTokens();

    for (std::unique_ptr<Token>& token : tokens) {
        cout << token->toString() << "\n";
    }
}