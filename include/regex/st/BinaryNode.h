//
// Created by user on 03.04.2026.
//

#ifndef LAB2_BINARYNODE_H
#define LAB2_BINARYNODE_H

#include "STNode.h"
#include <memory>
class OrNode : public STnode {
private:
    std::unique_ptr<STnode> left;
    std::unique_ptr<STnode> right;
    public:
    OrNode(std::unique_ptr<STnode> left, std::unique_ptr<STnode> right)
        : left(std::move(left)), right(std::move(right)) {}

    [[nodiscard]] bool nullable() const override;

    [[nodiscard]] std::set<int> firstPos() const override;

    [[nodiscard]] std::set<int> lastPos() const override;

    void computerFollowPos(std::map<int, std::set<int>> &followPosTable) const override;

    void fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const override;
};

class ConcatNode : public STnode {
private:
    std::unique_ptr<STnode> left;
    std::unique_ptr<STnode> right;
    public:
    ConcatNode(std::unique_ptr<STnode> left, std::unique_ptr<STnode> right)
        : left(std::move(left)), right(std::move(right)) {}

    [[nodiscard]] bool nullable() const override;
    [[nodiscard]] std::set<int> firstPos() const override;

    [[nodiscard]] std::set<int> lastPos() const override;

    void computerFollowPos(std::map<int, std::set<int>> &followPosTable) const override;

    void fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const override;
};


#endif //LAB2_BINARYNODE_H