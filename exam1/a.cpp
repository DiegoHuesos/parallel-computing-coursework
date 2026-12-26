#include <omp.h>
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    // indica el tamanio de la cartera de clientes
    long long int numero_clientes = 100000000;

    // indica el numero de threads
    int number_threads = 10;

    // puede utilizarse para indicar el numero de clientes con un score crediticio malo
    long long int malos = 0;

    // puede utilizarse para indicar el numero de clientes con un score crediticio bueno
    long long int buenos = 0;

    // indica el tamanio de la cartera de clientes
    int* scores_crediticios {new int[numero_clientes]{}};

    // Semilla fija para comparar los tres programas.
    std::srand(42);

    // Crea aleatoriamente los scores crediticios de la cartera de clientes
    for (long long int i=0; i < numero_clientes; i++) {
        // Numero aleatorio del 1 al 100
        scores_crediticios[i] = rand() % 100 + 1;
    }

    // Indica el numero de hilos a crear en la region paralela
    omp_set_num_threads(number_threads);
    int i = 0;
    int chunk_size = 100;

    // Inicia el conteo del tiempo
    const clock_t begin_time = clock();

    #pragma omp parallel shared(numero_clientes, malos, buenos, scores_crediticios, chunk_size) private(i)
    {
        #pragma omp for schedule(dynamic, chunk_size) reduction(+:buenos, malos)
            for (i = 0; i < numero_clientes; i++)
            {
                if (scores_crediticios[i] <= 50)
                {
                    #pragma omp atomic
                    malos += 1;
                } else {
                    #pragma omp atomic
                    buenos += 1;
                }

            }

    }

    // Imprime el tiempo de ejecucion
    float exec_time = float( clock () - begin_time ) /  CLOCKS_PER_SEC;
    std::cout << "Tiempo de ejecucion: " << exec_time << " segundos" << std::endl;

    std::cout << "La cantidad de clientes con un score crediticio malo es: " << malos << "\n";
    std::cout << "La cantidad de clientes con un score crediticio bueno es: " << buenos << "\n";

    delete[] scores_crediticios;
}
