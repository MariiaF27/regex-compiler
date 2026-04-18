//
// Created by user on 05.04.2026.
//

#include "../../include/regex/st/GroupNode.h"

[[nodiscard]] bool GroupNode::nullable() const {
    return child->nullable();
}
[[nodiscard]] std::set<int> GroupNode::firstPos() const {
    return child->firstPos();
}
[[nodiscard]] std::set<int> GroupNode::lastPos() const {
    return child->lastPos();
}

void GroupNode::computerFollowPos(std::map<int, std::set<int>> &followPosTable) const {
    child->computerFollowPos(followPosTable);
}

void GroupNode::fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const {
    if (child) {
        child->fillPosMap(posMap, alphabet, endId);
    }
}

