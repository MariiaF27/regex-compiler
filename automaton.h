//
// Created by user on 03.04.2026.
//

#ifndef LAB2_AUTOMATON_H
#define LAB2_AUTOMATON_H

#include <string>

class Automaton {
    public:
    virtual ~Automaton() = default;
    virtual bool accept(const std::string& str) const = 0;

};


#endif //LAB2_AUTOMATON_H