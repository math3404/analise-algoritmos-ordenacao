"""Executa e salva os experimentos de desempenho dos cinco algoritmos."""
from __future__ import annotations

import csv
import platform
import random
import statistics
import sys
import time
from pathlib import Path

from ordenacao import ALGORITMOS

SEMENTE = 20261128
TAMANHOS = [500, 1000, 2000, 4000]
REPETICOES = 3
PADROES = ["Aleatoria", "Ordenada", "Inversa"]


def criar_entrada(n: int, padrao: str, rng: random.Random) -> list[int]:
    if padrao == "Aleatoria":
        return rng.sample(range(n * 10), n)
    if padrao == "Ordenada":
        return list(range(n))
    if padrao == "Inversa":
        return list(range(n - 1, -1, -1))
    raise ValueError(f"Padrao desconhecido: {padrao}")


def main() -> None:
    saida = Path(__file__).with_name("resultados.csv")
    linhas = []
    rng = random.Random(SEMENTE)
    entradas = {
        (n, padrao): criar_entrada(n, padrao, rng)
        for n in TAMANHOS
        for padrao in PADROES
    }
    referencias = {chave: sorted(dados) for chave, dados in entradas.items()}

    for n in TAMANHOS:
        for padrao in PADROES:
            entrada = entradas[(n, padrao)]
            referencia = referencias[(n, padrao)]
            for nome, funcao in ALGORITMOS.items():
                tempos = []
                for _ in range(REPETICOES):
                    copia = entrada.copy()
                    inicio = time.perf_counter()
                    resultado = funcao(copia)
                    duracao = time.perf_counter() - inicio
                    if resultado != referencia:
                        raise AssertionError(
                            f"Falha: {nome}, n={n}, padrao={padrao}"
                        )
                    tempos.append(duracao)

                mediana = statistics.median(tempos)
                linhas.append({
                    "algoritmo": nome,
                    "padrao": padrao,
                    "tamanho_n": n,
                    "tempo_mediano_s": f"{mediana:.9f}",
                    "repeticoes": REPETICOES,
                    "semente": SEMENTE,
                })
                print(
                    f"{nome:15s} | {padrao:10s} | "
                    f"n={n:4d} | {mediana:.6f} s"
                )

    with saida.open("w", newline="", encoding="utf-8") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=list(linhas[0].keys()))
        escritor.writeheader()
        escritor.writerows(linhas)

    print("\nArquivo salvo:", saida)
    print("Python:", sys.version.split()[0])
    print("Plataforma:", platform.platform())
    print("Processador:", platform.processor() or "nao informado pelo sistema")


if __name__ == "__main__":
    main()
