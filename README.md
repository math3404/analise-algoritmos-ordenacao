# Análise de Algoritmos de Ordenação (C++)

Projeto acadêmico de Estrutura de Dados para implementar e comparar cinco algoritmos clássicos de ordenação.

## Identificação
- **Aluno:** Matheus Fernandes Rodrigues
- **Curso:** Estrutura de Dados
- **Professor:** Danilo dos Santos Bezerra
- **Data:** 28/11/2026

## Algoritmos
- Insertion Sort
- Selection Sort
- Bubble Sort (com parada antecipada)
- Merge Sort
- Quick Sort (particionamento de Lomuto, último elemento como pivô)

## Arquivos
| Arquivo | Descrição |
|---|---|
| `ordenacao.hpp` | Declarações das funções de ordenação. |
| `ordenacao.cpp` | Implementação dos cinco algoritmos. |
| `experimentos.cpp` | Programa de benchmark e geração de CSV. |
| `testes.cpp` | Testes de corretude com casos variados. |
| `resultados.csv` | Medições obtidas na execução C++ incluída no projeto. |
| `Makefile` | Atalhos para compilar, testar e executar o benchmark. |

## Requisitos
- Compilador C++ com suporte a C++17 (g++ ou clang++).
- Não há bibliotecas externas.

## Compilar e executar

### Executar testes
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic ordenacao.cpp testes.cpp -o testes
./testes
```

### Executar experimentos
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic ordenacao.cpp experimentos.cpp -o experimentos
./experimentos
```

O programa gera ou sobrescreve `resultados.csv` no diretório atual.

## Metodologia
- Vetores de 500, 1.000, 2.000 e 4.000 elementos.
- Três condições: aleatória, ordenada e inversa.
- Três repetições por combinação; o resultado apresentado é a mediana.
- Semente pseudoaleatória fixa: `20261128`.
- A cópia do vetor ocorre antes de iniciar o cronômetro.
- Cada saída é conferida com a ordenação de referência da biblioteca padrão (`std::sort`).
- O tempo é medido com `std::chrono::steady_clock` e registrado em segundos.

## Observação sobre Quick Sort
O último elemento é usado como pivô. Isso permite observar o pior caso O(n²) em sequências já ordenadas ou em ordem inversa. A escolha do pivô influencia o desempenho; outras estratégias podem produzir tempos diferentes.

## Interpretação dos resultados
Os tempos variam de acordo com o processador, compilador, opções de otimização, sistema operacional e carga da máquina. Compare as tendências entre algoritmos sob o mesmo ambiente. Os números do CSV correspondem à execução C++ incluída; repetir o experimento pode produzir pequenas diferenças.
