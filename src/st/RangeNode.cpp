//
// Created by user on 05.04.2026.
//

#include "../../include/regex/st/RangeNode.h"

[[nodiscard]] bool RangeNode::nullable() const {
    return (min == 0) || child->nullable();
}
[[nodiscard]] std::set<int> RangeNode::firstPos() const {
    return child->firstPos();
}
[[nodiscard]] std::set<int> RangeNode::lastPos() const {
    return child->lastPos();
}

void RangeNode::computerFollowPos(std::map<int, std::set<int>> &followPosTable) const {
    child->computerFollowPos(followPosTable);
    if (max>1 || max==-1) {
        for (int i : child->lastPos()) {
            auto cFirst = child->firstPos();
            followPosTable[i].insert(cFirst.begin(), cFirst.end());
        }
    }
}

void RangeNode::fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const {
    if (child) {
        child->fillPosMap(posMap, alphabet, endId);
    }
}
