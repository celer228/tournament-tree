#include "tourtree.hpp"
#include <iomanip>

TournamentTree::TournamentTree(const std::vector<int> &arr)
{
    buildTree(arr);
}

void TournamentTree::buildTree(const std::vector<int> &arr)
{
    int n = arr.size();
    size = std::pow(2, std::ceil(std::log2(n)));
    tree.resize(2 * size - 1, INT_MAX);

    for (int i = 0; i < n; ++i)
    {
        tree[size - 1 + i] = arr[i];
    }

    for (int i = size - 2; i >= 0; --i)
    {
        tree[i] = std::min(tree[2 * i + 1], tree[2 * i + 2]);
    }
}

int TournamentTree::getWinner() const
{
    return tree[0];
}

void TournamentTree::printTree() const
{
    int level = 0;
    int elementsInLevel = 1;

    for (int i = 0; i < tree.size(); ++i)
    {
        if (tree[i] != INT_MAX)
        {
            std::cout << std::setw(4) << tree[i] << " ";
        }
        else
        {
            std::cout << std::setw(4) << " ";
        }

        if ((i + 1) == elementsInLevel)
        {
            std::cout << std::endl;
            level++;
            elementsInLevel += std::pow(2, level);
        }
    }
}
