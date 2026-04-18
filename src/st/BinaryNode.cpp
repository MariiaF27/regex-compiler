//
// Created by user on 03.04.2026.
//

#include "../../include/regex/st/BinaryNode.h"

[[nodiscard]] bool OrNode::nullable() const {
    return left->nullable() || right->nullable();
}

[[nodiscard]] std::set<int> OrNode::firstPos() const {
    auto result = left->firstPos();
    auto rpos = right->firstPos();
    result.insert(rpos.begin(), rpos.end());
    return result;
}

[[nodiscard]] std::set<int> OrNode::lastPos() const {
    auto result = left->lastPos();
    auto rpos = right->lastPos();
    result.insert(rpos.begin(), rpos.end());
    return result;
}

void OrNode::computerFollowPos(std::map<int, std::set<int>> &followPosTable) const {
    left->computerFollowPos(followPosTable);
    right->computerFollowPos(followPosTable);
}

void OrNode::fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const {
    left->fillPosMap(posMap, alphabet, endId);
    right->fillPosMap(posMap, alphabet, endId);
}

//////////////////////////////////////////////////////////////////


[[nodiscard]] bool ConcatNode::nullable() const {
    return left->nullable() && right->nullable();
}
[[nodiscard]] std::set<int> ConcatNode::firstPos() const {
    if (left->nullable()) {
        auto result = left->firstPos();
        auto rpos = right->firstPos();
        result.insert(rpos.begin(), rpos.end());
        return result;
    }
    return left->firstPos();

}

[[nodiscard]] std::set<int> ConcatNode::lastPos() const {
    if (right->nullable()) {
        auto result = left->lastPos();
        auto rpos = right->firstPos();
        result.insert(rpos.begin(), rpos.end());
        return result;
    }
    return right->lastPos();
}

void ConcatNode::computerFollowPos(std::map<int, std::set<int>> &followPosTable) const {
    left->computerFollowPos(followPosTable);
    right->computerFollowPos(followPosTable);

    std::set<int> lLast = left->lastPos();
    std::set<int> rFirst = right->lastPos();

    for (int i : lLast) {
        followPosTable[i].insert(rFirst.begin(), rFirst.end());
    }
}

void ConcatNode::fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const {
    left->fillPosMap(posMap, alphabet, endId);
    right->fillPosMap(posMap, alphabet, endId);
}

