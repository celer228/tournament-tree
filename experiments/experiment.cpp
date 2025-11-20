#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <fstream> // Для работы с файлами

// Построение дерева турниров
std::vector<int> buildTournamentTree(const std::vector<int> &array)
{
    int n = array.size();
    int treeSize = 2 * n - 1;
    std::vector<int> tree(treeSize);

    // Листья дерева
    for (int i = 0; i < n; ++i)
    {
        tree[n - 1 + i] = array[i];
    }

    // Построение узлов дерева
    for (int i = n - 2; i >= 0; --i)
    {
        tree[i] = std::min(tree[2 * i + 1], tree[2 * i + 2]);
    }

    return tree;
}

// Сортировка с использованием дерева турниров
std::vector<int> tournamentSort(const std::vector<int> &array)
{
    int n = array.size();
    std::vector<int> sortedArray;
    std::vector<int> tempArray = array;

    while (!tempArray.empty())
    {
        std::vector<int> tree = buildTournamentTree(tempArray);

        // Минимальный элемент — корень дерева
        int minElement = tree[0];
        sortedArray.push_back(minElement);

        // Удаляем минимальный элемент
        auto it = std::find(tempArray.begin(), tempArray.end(), minElement);
        if (it != tempArray.end())
        {
            tempArray.erase(it);
        }
    }

    return sortedArray;
}

// Пузырьковая сортировка
void bubbleSort(std::vector<int> &array)
{
    size_t n = array.size();
    for (size_t i = 0; i < n - 1; ++i)
    {
        for (size_t j = 0; j < n - i - 1; ++j)
        {
            if (array[j] > array[j + 1])
            {
                std::swap(array[j], array[j + 1]);
            }
        }
    }
}

int main()
{
    using namespace std;
    using namespace chrono;

    // Размеры массивов для эксперимента
    vector<size_t> sizes = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 20000, 30000, 40000, 50000}; // Уменьшенные размеры из-за O(n^2) у Bubble Sort

    // Открытие файла для записи результатов
    ofstream resultsFile("results.csv");
    if (!resultsFile.is_open())
    {
        cerr << "Error opening file for writing results.\n";
        return 1;
    }

    // Запись заголовка
    resultsFile << "Size,TournamentSort(ms),BubbleSort(ms)\n";

    // Проведение экспериментов
    for (auto size : sizes)
    {
        vector<int> array(size);
        generate(array.begin(), array.end(), []()
                 { return rand() % 100000; });

        // Измерение времени работы TournamentSort
        auto start = high_resolution_clock::now();
        auto sorted1 = tournamentSort(array);
        auto end = high_resolution_clock::now();
        auto tournamentTime = duration_cast<milliseconds>(end - start).count();

        // Измерение времени работы Bubble Sort
        start = high_resolution_clock::now();
        auto bubbleArray = array;
        bubbleSort(bubbleArray);
        end = high_resolution_clock::now();
        auto bubbleSortTime = duration_cast<milliseconds>(end - start).count();

        // Запись результатов в файл
        resultsFile << size << "," << tournamentTime << "," << bubbleSortTime << "\n";

        cout << "Array size: " << size
             << " | TournamentSort: " << tournamentTime << " ms"
             << " | BubbleSort: " << bubbleSortTime << " ms\n";
    }

    // Закрытие файла
    resultsFile.close();
    cout << "Results saved to results.csv\n";

    return 0;
}
