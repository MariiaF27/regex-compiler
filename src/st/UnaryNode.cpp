//
// Created by user on 03.04.2026.
//

#include "../../include/regex/st/UnaryNode.h"

[[nodiscard]] bool StarNode::nullable() const {
    return true;
}
[[nodiscard]] std::set<int> StarNode::firstPos() const {
    return child->firstPos();
}
[[nodiscard]] std::set<int> StarNode::lastPos() const {
    return child->lastPos();
}

void StarNode::computerFollowPos(std::map<int, std::set<int>> &followPosTable) const {
    child->computerFollowPos(followPosTable);

    for (int i : child->lastPos()){
        auto cFirst = child->firstPos();
        followPosTable[i].insert(cFirst.begin(), cFirst.end());
    }
}

void StarNode::fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const {
    child->fillPosMap(posMap, alphabet, endId);
}

////////////////////////////////////////////////////////////////////////

[[nodiscard]] bool PlusNode::nullable() const { return child->nullable(); }
[[nodiscard]] std::set<int> PlusNode::firstPos() const {
    return child->firstPos();
}
[[nodiscard]] std::set<int> PlusNode::lastPos() const {
    return child->lastPos();
}
void PlusNode::computerFollowPos(std::map<int, std::set<int>> &followPosTable) const {
    child->computerFollowPos(followPosTable);
    for (int i : child->lastPos()) {
        auto cFirst = child->firstPos();
        followPosTable[i].insert(cFirst.begin(), cFirst.end());
    }
}

void PlusNode::fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const {
    child->fillPosMap(posMap, alphabet, endId);
}


////////////////////////////////////////////////////////////


[[nodiscard]] bool QuestionNode::nullable() const { return true; }
[[nodiscard]] std::set<int> QuestionNode::firstPos() const  {
    return child->firstPos();
}
[[nodiscard]] std::set<int> QuestionNode::lastPos() const {
    return child->lastPos();
}

void QuestionNode::computerFollowPos(std::map<int, std::set<int>> &followPosTable) const {
    child->computerFollowPos(followPosTable);
}

void QuestionNode::fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const {
    child->fillPosMap(posMap, alphabet, endId);
}

