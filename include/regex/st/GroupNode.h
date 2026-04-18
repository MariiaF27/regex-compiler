//
// Created by user on 05.04.2026.
//

#ifndef LAB2_GROUPNODE_H
#define LAB2_GROUPNODE_H

#include"STNode.h"
#include<string>
#include<memory>

class GroupNode : public STnode {
private:
    std::unique_ptr<STnode> child;
    std::string name;
    public:
    GroupNode(std::unique_ptr<STnode> child, std::string name)
        : child(std::move(child)), name(std::move(name)) {}

    [[nodiscard]] bool nullable() const override;

    [[nodiscard]] std::set<int> firstPos() const override;

    [[nodiscard]] std::set<int> lastPos() const override;

    void computerFollowPos(std::map<int, std::set<int>> &followPosTable) const override;

    void fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const override;

    [[nodiscard]] std::string getName() const {
        return name;
    }

};


#endif //LAB2_GROUPNODE_H