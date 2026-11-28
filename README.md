# Análise de Algoritmos de Ordenação

Projeto acadêmico de **Estrutura de Dados** para estudar, implementar e comparar cinco algoritmos clássicos de ordenação em Python.

## Identificação
- **Aluno:** Matheus Fernandes Rodrigues
- **Curso:** Estrutura de Dados
- **Professor:** Danilo dos Santos Bezerra
- **Data do relatório:** 28/11/2026

## Algoritmos implementados
- **Insertion Sort** — insere cada elemento na posição correta da parte já ordenada.
- **Selection Sort** — seleciona o menor elemento da parte ainda não ordenada.
- **Bubble Sort** — compara elementos adjacentes e utiliza parada antecipada quando uma passagem não realiza trocas.
- **Merge Sort** — divide a lista em partes menores e intercala as partes ordenadas.
- **Quick Sort** — versão iterativa com partição de Lomuto e pivô no último elemento.

As implementações ordenam em ordem crescente. Insertion Sort, Selection Sort e Bubble Sort modificam a lista recebida; Merge Sort devolve uma nova lista; Quick Sort modifica a lista recebida e evita recursão usando uma pilha explícita.

## Estrutura
| Arquivo | Descrição |
|---|---|
| `ordenacao.py` | Implementações dos cinco algoritmos e dicionário `ALGORITMOS`. |
| `experimentos.py` | Gera entradas, mede tempos e salva resultados CSV. |
| `testes.py` | Testes de corretude com listas vazias, pequenas, repetidas, negativas, ordenadas e inversas. |
| `resultados.csv` | Resultados experimentais da execução original do trabalho. |
| `.gitignore` | Arquivos ignorados pelo Git. |

## Requisitos
- Python 3.10 ou superior.
- Nenhuma dependência externa: os scripts usam apenas a biblioteca padrão.

## Como executar
Abra o terminal na pasta do projeto.

### Rodar testes
```bash
python -m unittest testes.py
```

### Reproduzir experimentos
```bash
python experimentos.py
```

O script grava ou sobrescreve `resultados.csv` na própria pasta.

## Metodologia dos experimentos
- Tamanhos: 500, 1.000, 2.000 e 4.000 elementos.
- Entradas: aleatórias, já ordenadas e em ordem inversa.
- Repetições: três medições por combinação de algoritmo, tamanho e distribuição.
- Estatística: mediana dos tempos, em segundos.
- Semente pseudoaleatória: `20261128`.
- A cópia do vetor é feita antes da medição.
- A saída é conferida com `sorted(entrada)`.

O CSV apresenta as colunas `algoritmo`, `padrao`, `tamanho_n`, `tempo_mediano_s`, `repeticoes` e `semente`.

## Observação sobre o Quick Sort
O pivô é sempre o último elemento do trecho processado. Essa escolha é simples para fins didáticos, mas pode gerar partições desequilibradas e tempo quadrático em entradas já ordenadas ou inversamente ordenadas. Outras estratégias de escolha do pivô podem produzir resultados diferentes.

## Interpretação
Os tempos absolutos variam conforme processador, sistema operacional, versão do Python e carga da máquina. Compare principalmente as tendências entre algoritmos e tipos de entrada no mesmo ambiente. Uma nova execução pode gerar resultados diferentes dos registrados no CSV incluído.
