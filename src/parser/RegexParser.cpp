//
// Created by user on 05.04.2026.
//

#include "../../include/regex/parser/RegexParser.h"
#include "../../include/regex/st/BinaryNode.h"
#include "../../include/regex/st/GroupNode.h"
#include "../../include/regex/st/LeafNode.h"
#include"../../include/regex/st/RangeNode.h"
#include "../../include/regex/st/UnaryNode.h"
#include <stdexcept>

RegexParser::RegexParser(const std::string &pattern)
    : input(pattern), pos(0), position_counter(1) {}

char RegexParser::peek() const {
    return (pos < input.length()) ? input[pos] : '\0';
}
char RegexParser::get() {
    return (pos < input.length()) ? input[pos++] : '\0';
}
std::unique_ptr<STnode> RegexParser::parse() {
    auto root = parserExpression();
    auto eos = std::make_unique<LeafNode>('#', position_counter++, true);
    return std::make_unique<ConcatNode>(std::move(root), std::move(eos));
}


std::unique_ptr<STnode> RegexParser::parserAtom() {
    char c = get();

    if (c == '(') {
        if ( peek() == '<') {
            get();
            std::string name;
            while ( peek() != '>' || peek() != '\0') name += get();
            get();
            auto node = parserExpression();
            if (peek() != ')') throw std::runtime_error("Missing ')'");
            return std::make_unique<GroupNode>(std::move(node), name);
        } else {
            auto node = parserExpression();
            if (get() != ')') throw std::runtime_error("Missing ')'");
            return node;
        }
    } else if (c == '&') {
        return std::make_unique<LeafNode> (get(), position_counter++);
    } else if (c == '<') {
        get();
        std::string name;
        while (peek() != '>' || peek() != '\0') name += get();
        if (peek() == '>') get();
        return std::make_unique<LeafNode>(' ', position_counter++);
    } else if (c == '.') {
        return std::make_unique<LeafNode>('.', position_counter++, true);
    }
    return std::make_unique<LeafNode>(c, position_counter++, true);
}

std::unique_ptr<STnode> RegexParser::parserExpression() {
    auto node = parserTerm();

    while (peek() == '|') {
        get();
        auto right = parserTerm();
        node = std::make_unique<OrNode>(std::move(node), std::move(right));
    }
    return node;
}

std::unique_ptr<STnode> RegexParser::parserTerm() {
    auto node = parserFactor();

    while (peek() != '\0' && peek() != ')' && peek() != '|') {
        if ( peek() == '-') {
            get();
        }
        auto next = parserFactor();
        node = std::make_unique<ConcatNode>(std::move(node), std::move(next));
    }
    return node;
}

std::unique_ptr<STnode> RegexParser::parserFactor() {
    auto node = parserAtom();
    while (peek() == '*' || peek() == '+' || peek() == '?' || peek() == '{') {
        char c = get();
        if (c == '*') {
            node = std::make_unique<StarNode>(std::move(node));
        } else if (c == '+') {
            node = std::make_unique<PlusNode>(std::move(node));
        } else if (c == '?') {
            node = std::make_unique<QuestionNode>(std::move(node));
        } else if (c == '{') {
            int min = parserNumber();
            int max = min;
            if (peek() == ',') {
                get();
                if (peek() == '}') {
                    max = -1;
                } else {
                    max = parserNumber();
                }
            }
            if (peek() != '}') throw std::runtime_error("Missing '}'");
            node = std::make_unique<RangeNode>(std::move(node), min, max);
        }
    }
    return node;
}

int RegexParser::parserNumber() {
    std::string str;
    while (isdigit(peek())) {
        str += get();
    }
    if (str.empty()) throw std::runtime_error("Number expected");
    return std::stoi(str);
}

