#include <iostream>
#include <omp.h>
#include <stdlib.h>
#include <time.h>

#define N 1000          
#define chunk 100       
#define mostrar 10      

void imprimirArreglo(float* d);

int main() {
    std::cout << "Suma de arreglos en paralelo con OpenMP\n";
    std::cout << "Iniciando con " << omp_get_max_threads() << " hilos disponibles.\n";

    float a[N], b[N], c[N];
    int i;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        a[i] = rand() % 100;
        b[i] = rand() % 100;
    }

#pragma omp parallel for \
    shared(a, b, c) private(i) \
    schedule(static, chunk)
    for (i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
    }

    std::cout << "-----------------------------------------------\n";
    std::cout << "Imprimiendo los primeros " << mostrar << " elementos:\n";
    std::cout << "Arreglo A: "; imprimirArreglo(a);
    std::cout << "Arreglo B: "; imprimirArreglo(b);
    std::cout << "Arreglo C (Suma): "; imprimirArreglo(c);
    std::cout << "-----------------------------------------------\n";

    return 0;
}

void imprimirArreglo(float* d) {
    for (int x = 0; x < mostrar; x++) {
        std::cout << d[x] << " - ";
    }
    std::cout << "...\n";
}