#include "ordenacao.hpp"
#include <cstddef>
#include <utility>
#include <vector>

void insertionSort(std::vector<int>& valores) {
    for (std::size_t i = 1; i < valores.size(); ++i) {
        const int chave = valores[i];
        std::size_t j = i;
        while (j > 0 && valores[j - 1] > chave) {
            valores[j] = valores[j - 1];
            --j;
        }
        valores[j] = chave;
    }
}

void selectionSort(std::vector<int>& valores) {
    for (std::size_t i = 0; i + 1 < valores.size(); ++i) {
        std::size_t menor = i;
        for (std::size_t j = i + 1; j < valores.size(); ++j) {
            if (valores[j] < valores[menor]) menor = j;
        }
        if (menor != i) std::swap(valores[i], valores[menor]);
    }
}

void bubbleSort(std::vector<int>& valores) {
    if (valores.size() < 2) return;
    for (std::size_t fim = valores.size() - 1; fim > 0; --fim) {
        bool trocou = false;
        for (std::size_t j = 0; j < fim; ++j) {
            if (valores[j] > valores[j + 1]) {
                std::swap(valores[j], valores[j + 1]);
                trocou = true;
            }
        }
        if (!trocou) break;
    }
}

namespace {
void intercalar(std::vector<int>& valores, std::vector<int>& auxiliar,
                std::size_t inicio, std::size_t meio, std::size_t fim) {
    std::size_t i = inicio, j = meio, k = inicio;
    while (i < meio && j < fim) {
        if (valores[i] <= valores[j]) auxiliar[k++] = valores[i++];
        else auxiliar[k++] = valores[j++];
    }
    while (i < meio) auxiliar[k++] = valores[i++];
    while (j < fim) auxiliar[k++] = valores[j++];
    for (std::size_t pos = inicio; pos < fim; ++pos) valores[pos] = auxiliar[pos];
}
void mergeSortRec(std::vector<int>& valores, std::vector<int>& auxiliar,
                  std::size_t inicio, std::size_t fim) {
    if (fim - inicio <= 1) return;
    const std::size_t meio = inicio + (fim - inicio) / 2;
    mergeSortRec(valores, auxiliar, inicio, meio);
    mergeSortRec(valores, auxiliar, meio, fim);
    intercalar(valores, auxiliar, inicio, meio, fim);
}
std::size_t particionar(std::vector<int>& valores, std::size_t inicio, std::size_t fim) {
    const int pivo = valores[fim];
    std::size_t indiceMenores = inicio;
    for (std::size_t j = inicio; j < fim; ++j) {
        if (valores[j] <= pivo) {
            std::swap(valores[indiceMenores], valores[j]);
            ++indiceMenores;
        }
    }
    std::swap(valores[indiceMenores], valores[fim]);
    return indiceMenores;
}
void quickSortRec(std::vector<int>& valores, std::size_t inicio, std::size_t fim) {
    if (inicio >= fim) return;
    const std::size_t pivo = particionar(valores, inicio, fim);
    if (pivo > inicio) quickSortRec(valores, inicio, pivo - 1);
    if (pivo < fim) quickSortRec(valores, pivo + 1, fim);
}
}

void mergeSort(std::vector<int>& valores) {
    if (valores.size() < 2) return;
    std::vector<int> auxiliar(valores.size());
    mergeSortRec(valores, auxiliar, 0, valores.size());
}
void quickSort(std::vector<int>& valores) {
    if (valores.size() < 2) return;
    quickSortRec(valores, 0, valores.size() - 1);
}
