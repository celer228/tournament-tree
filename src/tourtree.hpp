#ifndef TOURTREE_HPP
#define TOURTREE_HPP

#include <vector>
#include <iostream>
#include <cmath>
#include <climits>

class TournamentTree
{
private:
    std::vector<int> tree;
    int size;

    void buildTree(const std::vector<int> &arr);

public:
    TournamentTree(const std::vector<int> &arr);
    int getWinner() const;
    void printTree() const;
};

#endif