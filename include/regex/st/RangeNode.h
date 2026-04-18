//
// Created by user on 05.04.2026.
//

#ifndef LAB2_RANGENODE_H
#define LAB2_RANGENODE_H

#include"STNode.h"
#include<memory>
class RangeNode : public STnode{
private:
    std::unique_ptr<STnode> child;
    int min;
    int max;

public:
    RangeNode(std::unique_ptr<STnode> child, int min, int max) : child(std::move(child)), min(min), max(max) {}

    [[nodiscard]] bool nullable() const override;

    [[nodiscard]] std::set<int> firstPos() const override;
    [[nodiscard]] std::set<int> lastPos() const override;

    void computerFollowPos(std::map<int, std::set<int>> &followPosTable) const override;

    void fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const override;
};


#endif //LAB2_RANGENODE_H