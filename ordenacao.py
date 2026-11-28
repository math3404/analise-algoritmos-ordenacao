"""Implementacoes didaticas de algoritmos de ordenacao (em ordem crescente)."""


def insertion_sort(a):
    """Insertion Sort: insere cada elemento na posicao correta do prefixo."""
    for i in range(1, len(a)):
        chave = a[i]
        j = i - 1
        while j >= 0 and a[j] > chave:
            a[j + 1] = a[j]
            j -= 1
        a[j + 1] = chave
    return a


def selection_sort(a):
    """Selection Sort: seleciona o menor elemento da parte ainda nao ordenada."""
    n = len(a)
    for i in range(n - 1):
        menor = i
        for j in range(i + 1, n):
            if a[j] < a[menor]:
                menor = j
        if menor != i:
            a[i], a[menor] = a[menor], a[i]
    return a


def bubble_sort(a):
    """Bubble Sort com parada antecipada quando uma passagem nao troca elementos."""
    n = len(a)
    for fim in range(n - 1, 0, -1):
        trocou = False
        for j in range(fim):
            if a[j] > a[j + 1]:
                a[j], a[j + 1] = a[j + 1], a[j]
                trocou = True
        if not trocou:
            break
    return a


def merge_sort(a):
    """Merge Sort: divide recursivamente e intercala as metades ordenadas."""
    if len(a) <= 1:
        return a
    meio = len(a) // 2
    esquerda = merge_sort(a[:meio])
    direita = merge_sort(a[meio:])
    i = j = 0
    resultado = []
    while i < len(esquerda) and j < len(direita):
        if esquerda[i] <= direita[j]:
            resultado.append(esquerda[i])
            i += 1
        else:
            resultado.append(direita[j])
            j += 1
    resultado.extend(esquerda[i:])
    resultado.extend(direita[j:])
    return resultado


def quick_sort(a):
    """Quick Sort iterativo com particionamento de Lomuto e pivo no ultimo item.

    A versao iterativa evita limite de profundidade de recursao do Python, mas
    mantem a sensibilidade do pivo fixo: entradas ordenadas podem gerar O(n^2).
    """
    if len(a) <= 1:
        return a
    pilha = [(0, len(a) - 1)]
    while pilha:
        inicio, fim = pilha.pop()
        if inicio >= fim:
            continue
        pivo = a[fim]
        i = inicio
        for j in range(inicio, fim):
            if a[j] <= pivo:
                a[i], a[j] = a[j], a[i]
                i += 1
        a[i], a[fim] = a[fim], a[i]
        if inicio < i - 1:
            pilha.append((inicio, i - 1))
        if i + 1 < fim:
            pilha.append((i + 1, fim))
    return a


ALGORITMOS = {
    "Insertion Sort": insertion_sort,
    "Selection Sort": selection_sort,
    "Bubble Sort": bubble_sort,
    "Merge Sort": merge_sort,
    "Quick Sort": quick_sort,
}
