//
// Created by user on 03.04.2026.
//

#ifndef LAB2_UNARYNODE_H
#define LAB2_UNARYNODE_H
#include "STNode.h"
#include <memory>


class StarNode : public STnode {
    private:
    std::unique_ptr<STnode> child;
    public:

    explicit StarNode(std::unique_ptr<STnode> child)
        : child(std::move(child)) {}

    [[nodiscard]] bool nullable() const override;

    [[nodiscard]] std::set<int> firstPos() const override;

    [[nodiscard]] std::set<int> lastPos() const override;

    void computerFollowPos(std::map<int, std::set<int>> &followPosTable) const override;
    void fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const override;
};

class PlusNode : public STnode {
private:
    std::unique_ptr<STnode> child;
    public:
    explicit PlusNode(std::unique_ptr<STnode> child) : child(std::move(child)) {}

    [[nodiscard]] bool nullable() const override;
    [[nodiscard]] std::set<int> firstPos() const override;
    [[nodiscard]] std::set<int> lastPos() const override;
    void computerFollowPos(std::map<int, std::set<int>> &followPosTable) const override;
    void fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const override;
};

class QuestionNode : public STnode {
    private:
    std::unique_ptr<STnode> child;
    public:
    explicit QuestionNode(std::unique_ptr<STnode> child) : child(std::move(child)) {}

    [[nodiscard]] bool nullable() const override;
    [[nodiscard]] std::set<int> firstPos() const override;
    [[nodiscard]] std::set<int> lastPos() const override;

    void computerFollowPos(std::map<int, std::set<int>> &followPosTable) const override;
    void fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const override;
};



#endif //LAB2_UNARYNODE_H

