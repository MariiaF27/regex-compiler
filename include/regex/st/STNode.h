//
// Created by user on 03.04.2026.
//

#ifndef LAB2_STNode_H
#define LAB2_STNode_H

#include<set>
#include<map>


class STnode {
    public:
    virtual ~STnode() = default;

    [[nodiscard]] virtual bool nullable() const = 0;
    [[nodiscard]] virtual std::set<int> firstPos() const = 0;
    [[nodiscard]] virtual std::set<int> lastPos() const = 0;

    virtual void computerFollowPos(std::map<int, std::set<int>>& followPosTable) const = 0;

    virtual void fillPosMap(std::map<int, char>& posMap, std::set<char>& alphabet, int& endId) const = 0;

};


#endif //LAB2_STNode_H