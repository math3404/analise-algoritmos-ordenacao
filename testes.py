"""Testes simples de corretude para os cinco algoritmos."""
import unittest

from ordenacao import ALGORITMOS


class TestesOrdenacao(unittest.TestCase):
    def test_casos(self):
        entradas = [
            [],
            [1],
            [2, 1],
            [5, 3, 8, 4, 2],
            [4, 4, 1, 4, 2, 1],
            [-3, 7, 0, -10, 2],
            list(range(100)),
            list(range(100, 0, -1)),
        ]

        for nome, algoritmo in ALGORITMOS.items():
            for entrada in entradas:
                with self.subTest(algoritmo=nome, entrada=entrada[:8]):
                    resultado = algoritmo(entrada.copy())
                    self.assertEqual(resultado, sorted(entrada))


if __name__ == "__main__":
    unittest.main()
