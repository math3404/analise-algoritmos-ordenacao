#include "ordenacao.hpp"
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::pair<std::string, void(*)(std::vector<int>&)>> algoritmos = {
        {"Insertion Sort", insertionSort}, {"Selection Sort", selectionSort},
        {"Bubble Sort", bubbleSort}, {"Merge Sort", mergeSort}, {"Quick Sort", quickSort}
    };
    const std::vector<std::vector<int>> casos = {
        {}, {1}, {2, 1}, {5, 3, 8, 4, 2}, {4, 4, 1, 4, 2, 1}, {-3, 7, 0, -10, 2},
        [] { std::vector<int> v(100); for (int i = 0; i < 100; ++i) v[i] = i; return v; }(),
        [] { std::vector<int> v(100); for (int i = 0; i < 100; ++i) v[i] = 99 - i; return v; }()
    };
    for (const auto& [nome, algoritmo] : algoritmos) {
        for (const auto& entrada : casos) {
            auto resultado = entrada;
            algoritmo(resultado);
            auto esperado = entrada;
            std::sort(esperado.begin(), esperado.end());
            if (resultado != esperado) {
                std::cerr << "Falha no teste: " << nome << '\n';
                return 1;
            }
        }
        std::cout << "OK: " << nome << '\n';
    }
    std::cout << "Todos os testes passaram.\n";
    return 0;
}
