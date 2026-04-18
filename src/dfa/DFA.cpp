//
// Created by user on 03.04.2026.
//

#include "../../include/regex/dfa/DFA.h"
#include"../../include/regex/st/LeafNode.h"
#include<queue>
#include<iostream>

DFA::DFA(std::unique_ptr<STnode> root) {

    root->fillPosMap(posToSymbol, alphabet, endID);
    root->computerFollowPos(followPosTable);

    std::map<std::set<int>, int> setsToStateId;
    std::queue<std::set<int>> unprocessedSets;

    std::set<int> startPos = root->firstPos();
    startState = 0;
    setsToStateId[startPos] = startState;
    unprocessedSets.push(startPos);

    int nextId = 1;
    while (!unprocessedSets.empty()) {
        std::set<int> currentSet = unprocessedSets.front();
        unprocessedSets.pop();
        int currentSetId = setsToStateId[currentSet];
        if (currentSet.count(endID)) {
            finalStates.insert(currentSetId);
        }
        for (char c : alphabet) {
            if (c == '#') continue;

            std::set<int> nextSet;
            for (int pos : currentSet) {
                if (posToSymbol[pos] == c) {
                    nextSet.insert(followPosTable[pos].begin(), followPosTable[pos].end());
                }
            }
            if (!nextSet.empty()) {
                if (setsToStateId.find(nextSet) == setsToStateId.end()) {
                    setsToStateId[nextSet] = nextId++;
                    unprocessedSets.push(nextSet);
                }
                transitionTable[currentSetId][c] = setsToStateId[nextSet];
                std::cout << "State " << currentSetId << " on char " << c
          << " goes to " << setsToStateId[nextSet] << std::endl;
            }
        }
    }
    std::cout << "endID = " << endID << std::endl;
    std::cout << "posToSymbol: ";
    for (auto& [pos, sym] : posToSymbol) {
        std::cout << pos << "->" << sym << " ";
    }
    std::cout << "endID = " << endID << std::endl;
    std::cout << "Total positions: " << posToSymbol.size() << std::endl;
    std::cout << std::endl;
    std::cout << "Total States: " << nextId << std::endl;
    std::cout << "Final States ID: ";
    for(int s : finalStates) std::cout << s << " ";
    std::cout << std::endl;

}
//
DFA DFA::complement() const {

    DFA result = *this;
    int trapState = -1;
    bool trapNeeded = false;

    int maxId = startState;
    for (auto const& [id, transition] : transitionTable) {
        maxId = std::max(maxId, id);
    }
    trapState = maxId + 1;
    //add trap states
    for (int i = 0; i<=maxId; ++i) {
        for (char c : alphabet) {
            if (result.transitionTable[i].find(c) == result.transitionTable[i].end()) {
                result.transitionTable[i][c] = trapState;
                trapNeeded = true;
            }
        }
    }
    //петли в ловушках
    if (trapNeeded) {
        for (char c : alphabet) {
            result.transitionTable[trapState][c] = trapState;
        }
    }
    std::set<int> NewFinalStates;
    int lastId = trapNeeded ? trapState : maxId;
    for (int i = 0; i<lastId; ++i) {
        if (finalStates.find(i) == finalStates.end()) {
            NewFinalStates.insert(i);
        }
    }
    result.finalStates = NewFinalStates;
    return result;
}

//пересечение
DFA DFA::intersection(const DFA &lhs, const DFA &rhs) {
    DFA result;
    result.alphabet = lhs.alphabet;

    std::map<std::pair<int,int>, int> pairToId;
    std::queue<std::pair<int, int>> queue;

    std::pair<int, int> startPair = {lhs.startState, rhs.startState};
    pairToId[startPair] = 0;
    result.startState = 0;
    queue.push(startPair);

    int nextId = -1;
    while (!queue.empty()) {
        auto curr = queue.front();
        queue.pop();
        int currId = pairToId[curr];

        if (lhs.finalStates.count(currId) && rhs.finalStates.count(currId)) {
            result.finalStates.insert(currId);
        }
        for (char c : result.alphabet) {
            int nextL = lhs.transitionTable.count(currId) && lhs.transitionTable.at(currId).count(c)
                ? lhs.transitionTable.at(currId).at(c) : -1;
            int nextR = rhs.transitionTable.count(currId) && rhs.transitionTable.at(currId).count(c)
                ? rhs.transitionTable.at(currId).at(c) : -1;
            std::pair<int, int> nextPair = {nextL, nextR};
            if (pairToId.find(nextPair) == pairToId.end()) {
                pairToId[nextPair] = nextId++;
                queue.push(nextPair);
            }
            result.transitionTable[currId][c] = pairToId[nextPair];
        }
    }
    return result;
}

//объединение
DFA DFA::unification(const DFA &lhs, const DFA &rhs) {
    DFA result;
    result.alphabet = lhs.alphabet;
    result.alphabet.insert(rhs.alphabet.begin(), rhs.alphabet.end());

    std::map<std::pair<int, int>, int> pairToId;
    std::queue<std::pair<int, int>> queue;

    std::pair<int, int> startPair = {lhs.startState, rhs.startState};
    pairToId[startPair] = 0;
    result.startState = 0;
    queue.push(startPair);

    int nextId = -1;

    while (!queue.empty()) {
        auto curr = queue.front();
        queue.pop();
        int currId = pairToId[curr];

        if (lhs.finalStates.count(currId) || rhs.finalStates.count(currId)) {
            result.finalStates.insert(currId);
        }
        for (char c : result.alphabet) {
            int nextL = (lhs.transitionTable.count(currId) && lhs.transitionTable.at(currId).count(c))
                ? lhs.transitionTable.at(currId).at(c) : -1;
            int nextR = rhs.transitionTable.count(currId) && rhs.transitionTable.at(currId).at(c)
                ? rhs.transitionTable.at(currId).at(c) : -1;
            std::pair nextPair = {nextL, nextR};
            if (pairToId.find(nextPair) ==pairToId.end()) {
                pairToId[nextPair] = nextId++;
                queue.push(nextPair);
            }
            result.transitionTable[currId][c] = pairToId[nextPair];
        }
    }
    return result;
}
//разность
DFA DFA::difference(const DFA &lhs, const DFA &rhs) {
    return intersection(lhs, rhs.complement());
}

DFA DFA::reverse(const DFA& dfa) const {
    return DFA();
}

std::string DFA::toRegex() const {
    return "";
}

bool DFA::isIsomorphic(const DFA &lhs, const DFA& rhs) const {
    return false;
}


bool DFA::accept(const std::string &str) const {
    int currentState = startState;

    for (char c : str) {
        if (transitionTable.find(currentState) == transitionTable.end()) {
            return false;
        }
        auto const& transitions = transitionTable.at(currentState);
        if (transitions.find(c) == transitions.end()) {
            return false;
        }
        currentState = transitions.at(c);
    }
    return finalStates.find(currentState) != finalStates.end();
}

