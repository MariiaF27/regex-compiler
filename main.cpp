#include <iostream>
#include "include/regex/parser/RegexParser.h"
#include "include/regex/dfa/DFA.h"

int main() {
    std::string regex;
    std::cout << "Enter regex: ";
    std::cin >> regex; // Например: (a|b)*abb

    try {

        RegexParser parser(regex);
        auto root = parser.parse();

        DFA myDfa(std::move(root));

        std::cout << "DFA built successfully!" << std::endl;

        std::string text;
        while (true) {
            std::cout << "Enter text to check (or 'exit'): ";
            std::cin >> text;
            if (text == "exit") break;

            if (myDfa.accept(text)) {
                std::cout << "match" << std::endl;
            } else {
                std::cout << "no match" << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Parser error: " << e.what() << std::endl;
    }
    return 0;
}
