/*
 * Cribado Binario Dual de 64 bits (Dual 64-bit Modular Block Sieve)
 * Autor: César Sainz García (2026)
 * Descripción: Filtro rápido para candidatos a primos de gran tamaño (ej. 4096 bits)
 *              en una única lectura lineal de memoria usando aritmética modular en base 2^64.
 *              Limpia simultáneamente los factores primos de 2^64 - 1 (3, 5, 17, 257, 65537)
 *              y 2^64 + 1 (274177, 67280421310721).
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

// Filtra candidatos de N palabras de 64 bits (little-endian) en una sola pasada de memoria
bool filtro_dual_64bit(const uint64_t *bloques, int n_palabras) {
    uint64_t suma_pos = 0; // Acumulador mod (2^64 - 1)
    uint64_t suma_alt = 0; // Acumulador mod (2^64 + 1)

    for (int i = 0; i < n_palabras; i++) {
        uint64_t w = bloques[i];

        // 1. Suma directa con acarreo circular (end-around carry) para mod (2^64 - 1)
        uint64_t prev = suma_pos;
        suma_pos += w;
        if (suma_pos < prev) {
            suma_pos++;
            if (suma_pos == 0) suma_pos = 1; // Evita desbordamiento doble
        }

        // 2. Suma alterna para mod (2^64 + 1)
        if ((i & 1) == 0) {
            uint64_t prev_a = suma_alt;
            suma_alt += w;
            if (suma_alt < prev_a) {
                // w + suma_alt >= 2^64 => mod (2^64 + 1) equivale a restar 1
                suma_alt--;
            }
        } else {
            uint64_t prev_a = suma_alt;
            suma_alt -= w;
            if (suma_alt > prev_a) {
                // Underflow: mod (2^64 + 1) equivale a sumar 1
                suma_alt++;
            }
        }
    }

    // Ajuste final de residuos máximos
    if (suma_pos == UINT64_MAX) suma_pos = 0;

    // Comprobación contra los 5 primos de Fermat contenidos en 2^64 - 1
    if (suma_pos % 3 == 0 ||
        suma_pos % 5 == 0 ||
        suma_pos % 17 == 0 ||
        suma_pos % 257 == 0 ||
        suma_pos % 65537 == 0) {
        return false; // Compuesto descartado
    }

    // Comprobación contra los factores primos contenidos en 2^64 + 1
    if (suma_alt % 274177ULL == 0 ||
        suma_alt % 67280421310721ULL == 0) {
        return false; // Compuesto descartado
    }

    return true; // Supera el filtro dual
}

int main(void) {
    // Ejemplo de prueba con un entero de 512 bits (8 palabras de 64 bits)
    uint64_t candidato_ejemplo[8] = {
        0x123456789ABCDEF1ULL, 0x0FEDCBA987654321ULL,
        0xA5A5A5A5A5A5A5A5ULL, 0x5A5A5A5A5A5A5A5AULL,
        0x1111222233334444ULL, 0x5555666677778888ULL,
        0x9999AAAABBBBCCCCULL, 0xDDDDEEEEFFFF0003ULL
    };

    bool pasa = filtro_dual_64bit(candidato_ejemplo, 8);
    printf("Resultado del filtro dual de 64 bits: %s\n",
           pasa ? "CANDIDATO VALIDO (pasa a Miller-Rabin)" : "COMPUESTO DESCARTADO");
    return 0;
}
