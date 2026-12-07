# Cribado Binario Dual de 64 bits (Dual 64-bit Modular Block Sieve)
[![DOI](https://zenodo.org)](https://doi.org/10.5281/zenodo.24946057)


**Autor:** César Sainz García (2026)  
**Obra de referencia:** *El Código Oculto de los Números: Cálculo por Bloques Visuales y Cribado de Alta Escala*

---

## Descripción General

Este repositorio contiene la implementación de referencia en **C** y el banco de pruebas en **Python** del **Cribado Binario Dual de 64 bits**, una extensión computacional de los métodos de reducción por bloques aplicados a enteros multiprecisión (como candidatos primos RSA de 2048 o 4096 bits).

En lugar de recorrer la memoria múltiples veces mediante división sucesiva (*trial division*) para cada factor primo pequeño, el algoritmo agrupa el número gigante en palabras nativas de 64 bits ($B = 2^{64}$) y aplica en una **única pasada lineal**:

1. **Suma directa de palabras ($mod\ 2^{64} - 1$):** Filtra simultáneamente los 5 primos de Fermat conocidos: `3, 5, 17, 257, 65537`.
2. **Suma alterna de palabras ($mod\ 2^{64} + 1$):** Filtra simultáneamente los divisores primos `274177` y `67280421310721`.

---

## Estructura del Repositorio

* `cribado_dual_64bit.c`: Implementación en C estándar (`C99`) con acarreo circular (*end-around carry*) en registros de 64 bits.
* `benchmark_dual_64bit.py`: Script de verificación y comparación de rendimiento frente al cribado tradicional palabra por palabra.
* `El_Codigo_Oculto_de_los_Numeros_V3.pdf`: Cuaderno Técnico Integral ampliado con la Parte VII dedicada a esta arquitectura binaria.

---

## Compilación y Ejecución Rápida

### En C (GCC / Clang)
```bash
gcc -O3 -Wall cribado_dual_64bit.c -o cribado_dual
./cribado_dual
```

### En Python 3
```bash
python3 benchmark_dual_64bit.py
```

---

## Licencia y Cita

© 2026 César Sainz García. Se permite el uso, reproducción y distribución con fines educativos, divulgativos o de investigación citando expresamente al autor y la fuente original.
