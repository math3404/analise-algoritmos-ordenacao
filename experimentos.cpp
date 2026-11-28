#include "ordenacao.hpp"
#include <algorithm>
#include <chrono>
#include <functional>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

struct Algoritmo {
    std::string nome;
    std::function<void(std::vector<int>&)> executar;
};

std::vector<int> criarEntrada(int n, const std::string& padrao, std::mt19937& gerador) {
    std::vector<int> valores(static_cast<std::size_t>(n));
    std::iota(valores.begin(), valores.end(), 0);
    if (padrao == "Aleatoria") std::shuffle(valores.begin(), valores.end(), gerador);
    else if (padrao == "Inversa") std::reverse(valores.begin(), valores.end());
    return valores;
}

double mediana(std::vector<double> tempos) {
    std::sort(tempos.begin(), tempos.end());
    const std::size_t meio = tempos.size() / 2;
    if (tempos.size() % 2 == 1) return tempos[meio];
    return (tempos[meio - 1] + tempos[meio]) / 2.0;
}

int main() {
    constexpr unsigned int SEMENTE = 20261128;
    const std::vector<int> tamanhos = {500, 1000, 2000, 4000};
    const std::vector<std::string> padroes = {"Aleatoria", "Ordenada", "Inversa"};
    constexpr int REPETICOES = 3;
    const std::vector<Algoritmo> algoritmos = {
        {"Insertion Sort", insertionSort}, {"Selection Sort", selectionSort},
        {"Bubble Sort", bubbleSort}, {"Merge Sort", mergeSort}, {"Quick Sort", quickSort}
    };
    std::mt19937 gerador(SEMENTE);
    std::ofstream arquivo("resultados.csv");
    if (!arquivo) {
        std::cerr << "Nao foi possivel criar resultados.csv\n";
        return 1;
    }
    arquivo << "algoritmo,padrao,tamanho_n,tempo_mediano_s,repeticoes,semente\n";
    arquivo << std::fixed << std::setprecision(9);

    for (int n : tamanhos) {
        for (const auto& padrao : padroes) {
            const std::vector<int> entrada = criarEntrada(n, padrao, gerador);
            auto referencia = entrada;
            std::sort(referencia.begin(), referencia.end());
            for (const auto& algoritmo : algoritmos) {
                std::vector<double> tempos;
                for (int repeticao = 0; repeticao < REPETICOES; ++repeticao) {
                    std::vector<int> copia = entrada; // fora da cronometragem
                    const auto inicio = std::chrono::steady_clock::now();
                    algoritmo.executar(copia);
                    const auto fim = std::chrono::steady_clock::now();
                    if (copia != referencia) {
                        std::cerr << "Falha de ordenacao: " << algoritmo.nome
                                  << ", n=" << n << ", padrao=" << padrao << "\n";
                        return 2;
                    }
                    const std::chrono::duration<double> duracao = fim - inicio;
                    tempos.push_back(duracao.count());
                }
                const double tempo = mediana(tempos);
                arquivo << algoritmo.nome << ',' << padrao << ',' << n << ','
                        << tempo << ',' << REPETICOES << ',' << SEMENTE << '\n';
                std::cout << algoritmo.nome << " | " << padrao << " | n=" << n
                          << " | " << std::fixed << std::setprecision(6) << tempo << " s\n";
            }
        }
    }
    std::cout << "\nResultados gravados em resultados.csv\n";
    return 0;
}
