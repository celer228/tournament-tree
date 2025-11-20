#include "tourtree.hpp"
#include <random>

std::vector<int> generateRandomPlayers(int maxPlayers, int maxValue)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distPlayers(1, maxPlayers);
    std::uniform_int_distribution<> distValue(1, maxValue);

    int numPlayers = distPlayers(gen);
    std::vector<int> players(numPlayers);

    for (int i = 0; i < numPlayers; ++i)
    {
        players[i] = distValue(gen);
    }

    return players;
}

int main()
{
    const int maxPlayers = 10;
    const int maxValue = 100;

    std::vector<int> arr = generateRandomPlayers(maxPlayers, maxValue);

    std::cout << "Сгенерированные игроки: ";
    for (int val : arr)
    {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    TournamentTree tTree(arr);

    std::cout << "Победитель: " << tTree.getWinner() << std::endl;
    std::cout << "Дерево турниров: " << std::endl;
    tTree.printTree();

    return 0;
}
