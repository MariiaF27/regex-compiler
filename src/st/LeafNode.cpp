//
// Created by user on 03.04.2026.
//

#include "../../include/regex/st/LeafNode.h"

bool LeafNode::nullable() const { return false; }
[[nodiscard]] std::set<int> LeafNode::firstPos() const { return {position}; }
[[nodiscard]] std::set<int> LeafNode::lastPos() const { return {position}; }

void LeafNode::computerFollowPos(std::map<int, std::set<int>> &followPosTable) const {}

void LeafNode::fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int& endId) const {
    posMap[position] = symbol;
    if (symbol == '#' ) endId = position;
    else alphabet.insert(symbol);
}

