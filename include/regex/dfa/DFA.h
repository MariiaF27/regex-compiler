//
// Created by user on 03.04.2026.
//

#ifndef LAB2_DFA_H
#define LAB2_DFA_H

#include "../../../automaton.h"
#include<set>
#include<map>
#include<string>
#include<memory>
#include"../st/STNode.h"

class DFA : public Automaton {
private:
    int startState;
    std::set<int> finalStates;
    std::map<int, std::map<char, int>> transitionTable;
    std::set<char> alphabet;

    std::map<int, std::set<int>> followPosTable;
    std::map<int, char> posToSymbol;
    int endID;

    DFA() : startState(0), endID(-1){}
public:
    explicit DFA(std::unique_ptr<STnode> root);

    DFA complement() const;
    static DFA intersection(const DFA& lhs, const DFA& rhs);
    static  DFA unification(const DFA& lhs, const DFA& rhs);
    static DFA difference(const DFA& lhs, const DFA& rhs);

    DFA reverse(const DFA& dfa) const;
    std::string toRegex() const; // building k-path

    bool isIsomorphic(const DFA& lhs, const DFA& rhs) const; // for tests

    bool accept(const std::string &str) const override;
};


#endif //LAB2_DFA_H