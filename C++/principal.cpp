#include <iostream>
#include <omp.h>
#include <climits>

using namespace std;

int main() {
    int vector_size = 100;
    int* a = new int[vector_size];
    int* b = new int[vector_size];
    int* c = new int[vector_size];

    #pragma omp parallel for
    for(int i = 0; i < vector_size; i++){
        a[i] = b[i] = i+1;
        c[i] = a[i] + b[i];
    }

    int suma = 0;

    // Reduction +: suma
    #pragma omp parallel for reduction(+:suma)
    for(int i = 0; i < vector_size; i++){
        suma += c[i];
    }

    cout << "Suma: " << suma << "\n";

    // Reduction min: minimo
    int minimo = INT_MAX;
    #pragma omp parallel for reduction(min:minimo)
    for(int i = 0; i < vector_size; i++){
        if( (a[i] + b[i] ) < minimo){
            minimo = a[i] + b[i];
        }
    }

    cout << "Minimo: " << minimo << "\n";

    // Reducción lógica: buscar un valor en el arreglo.
    int encontrado = false;
    int valor_buscar = 4;

    #pragma omp parallel for reduction(||:encontrado)
    for(int i = 0; i < vector_size; i++){
        if( c[i] == valor_buscar){
            encontrado = true;
        }
    }

    cout << "Encontrado: " << encontrado << "\n";


    delete[] a;
    delete[] b;
    delete[] c;

    return 0;
}
