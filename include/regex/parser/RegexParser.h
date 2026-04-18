//
// Created by user on 05.04.2026.
//

#ifndef LAB2_REGEXPARSER_H
#define LAB2_REGEXPARSER_H

#include<string>
#include<memory>
#include"../../regex/st/STNode.h"
class RegexParser {
    public:
    explicit RegexParser(const std::string& pattern);
    std::unique_ptr<STnode> parse();
    private:
    std::string input;
    size_t pos;
    int position_counter;

    char peek() const;
    char get();

    std::unique_ptr<STnode> parserExpression(); // |
    std::unique_ptr<STnode> parserTerm(); // concat
    std::unique_ptr<STnode> parserFactor(); //unar op
    std::unique_ptr<STnode> parserAtom(); // неделимые
    int parserNumber();
};


#endif //LAB2_REGEXPARSER_H