"""
Benchmark: Cribado Tradicional vs. Cribado Binario Dual de 64 bits
Autor: César Sainz García (2026)
Descripción: Evalúa la tasa de descarte y el rendimiento computacional sobre candidatos
             impares aleatorios de 4096 bits (64 bloques de 64 bits).
"""

import random
import time

PRIMOS_2_64_MENOS_1 = (3, 5, 17, 257, 65537)
PRIMOS_2_64_MAS_1 = (274177, 67280421310721)
TODOS_LOS_PRIMOS = PRIMOS_2_64_MENOS_1 + PRIMOS_2_64_MAS_1
MASK_64 = (1 << 64) - 1


def entero_a_bloques_64(n: int, n_palabras: int = 64) -> list[int]:
    return [(n >> (64 * i)) & MASK_64 for i in range(n_palabras)]


def cribado_tradicional(bloques: list[int]) -> bool:
    for p in TODOS_LOS_PRIMOS:
        rem = 0
        for w in reversed(bloques):
            rem = ((rem << 64) | w) % p
        if rem == 0:
            return False
    return True


def cribado_dual_64bit(bloques: list[int]) -> bool:
    suma_pos = 0
    suma_alt = 0

    for i, w in enumerate(bloques):
        suma_pos += w
        if suma_pos > MASK_64:
            suma_pos = (suma_pos & MASK_64) + 1

        if i % 2 == 0:
            suma_alt += w
        else:
            suma_alt -= w

    for p in PRIMOS_2_64_MENOS_1:
        if suma_pos % p == 0:
            return False

    for p in PRIMOS_2_64_MAS_1:
        if suma_alt % p == 0:
            return False

    return True


def ejecutar_benchmark(total_candidatos: int = 10000, bits: int = 4096) -> None:
    n_palabras = bits // 64
    rng = random.Random(2026)

    print(f"Generando {total_candidatos:,} candidatos impares de {bits} bits...")
    candidatos = [
        entero_a_bloques_64(rng.getrandbits(bits) | 1, n_palabras)
        for _ in range(total_candidatos)
    ]

    t0 = time.perf_counter()
    validos_trad = sum(1 for c in candidatos if cribado_tradicional(c))
    t_trad = time.perf_counter() - t0

    t0 = time.perf_counter()
    validos_dual = sum(1 for c in candidatos if cribado_dual_64bit(c))
    t_dual = time.perf_counter() - t0

    assert validos_trad == validos_dual, "Discrepancia en el filtrado"
    descartados_pct = (1 - validos_dual / total_candidatos) * 100
    aceleracion = t_trad / t_dual if t_dual > 0 else 0.0

    print("-" * 60)
    print(f"Candidatos evaluados : {total_candidatos:,}")
    print(f"Descartados al vuelo : {total_candidatos - validos_dual:,} ({descartados_pct:.2f} %)")
    print(f"Tiempo tradicional   : {t_trad:.4f} s")
    print(f"Tiempo dual 64 bits  : {t_dual:.4f} s")
    print(f"Aceleracion obtenida : {aceleracion:.2f}x")
    print("-" * 60)


if __name__ == "__main__":
    ejecutar_benchmark(total_candidatos=10000, bits=4096)
