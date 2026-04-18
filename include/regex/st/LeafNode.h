//
// Created by user on 03.04.2026.
//

#ifndef LAB2_LEAFNODE_H
#define LAB2_LEAFNODE_H

#include"STNode.h"

class LeafNode : public STnode{
    private:
    char symbol;
    int position;
    bool is_special;
public:
    LeafNode(char symbol, int position, bool is_special=false) : symbol(symbol), position(position), is_special(is_special) {};

    bool nullable() const override;
    [[nodiscard]] std::set<int> firstPos() const override;
    [[nodiscard]] std::set<int> lastPos() const override;

    void computerFollowPos(std::map<int, std::set<int>> &followPosTable) const override;
    void fillPosMap(std::map<int, char> &posMap, std::set<char> &alphabet, int &endId) const override;

    [[nodiscard]] char getSymbol() const { return symbol; }
    [[nodiscard]] int getPosition() const { return position; }
    [[nodiscard]] bool isSpecial() const { return is_special; }
};


#endif //LAB2_LEAFNODE_H