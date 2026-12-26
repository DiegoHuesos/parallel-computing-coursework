#include <omp.h>
#include <iostream>
#include <cstdlib>
#include <ctime>

int main(){

    //indica el tamño de la carttera de clientes
    long long int numero_clientes = 100000000;

    //crea la cartera de clientes
    int* scores_crediticios = new int[numero_clientes];

    // Semilla fija para comparar los tres programas.
    std::srand(42);

    //Crea aleatoriamente los scores crediticios de la cartera de clientes
    for (long long int i = 0; i < numero_clientes; i++){
        scores_crediticios[i] = rand() % 100 + 1;
    }

    long long int malos = 0;
    long long int i;
    int num_threads = 12;//omp_get_max_threads();

    omp_set_num_threads(num_threads);
    // Inicia el conteo del tiempo

    double start = omp_get_wtime();

    #pragma omp parallel for reduction(+:malos)
    for (i = 0; i < numero_clientes; i++){
        if (scores_crediticios[i] <= 50)
            malos++;
    }

    // Imprime el tiempo de ejecucion

    // Imprime el tiempo de ejecucion
    double exec_time = omp_get_wtime() - start;
    std::cout << "Tiempo de ejecucion: " << exec_time << " segundos" << std::endl;

    std::cout << "Malos: " << malos << "\nBuenos: " << numero_clientes - malos << "\n";

    // Libera la memoria
    delete[] scores_crediticios;

    return 0;
}
