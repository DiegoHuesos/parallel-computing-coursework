#include <mpi.h>
#include <iostream>
#include <math.h>
#include <chrono>

using namespace std;

int main (int argc, char *argv[]) {

    // Rewrite this code using MPI
    const int MASTER = 0;
    int num_processes = 0;
    int process_id = 0;
    int name_length = 0;
    char host_name[MPI_MAX_PROCESSOR_NAME];

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &num_processes);
    MPI_Comm_rank(MPI_COMM_WORLD, &process_id);
    MPI_Get_processor_name(host_name, &name_length);

    int numeros, primeCount, totalPrimeCount, es_primo, j = 0;
    double maxLimit, start, end, elapsed_seconds;

    // Imprime el numero de procesos
    if(process_id == 0)
        cout << "Numero de procesos: " << num_processes << endl;

    // Prueba distintos rangos de numeros
    for(int numeros = 10; numeros < 100000000; numeros=numeros*10){
        // Contador de primos se inicia en 0 para cada rango
        primeCount = 0;
        // Inicia el contador de tiempo
        if(process_id == 0)
            start = MPI_Wtime();

        // Empieza a contar desde 2 porque 1 no es primo
        for (int i = 2 + process_id; i <= numeros; i+= num_processes) {
            maxLimit = sqrt(i);
            j = 2;
            es_primo = 1;
            while(j <= maxLimit && es_primo == 1){
                if(i % j == 0){ // No es primo
                    es_primo = 0;
                    break;
                }
                j++;
            }
            primeCount += es_primo;

        }
        MPI_Reduce(&primeCount, &totalPrimeCount, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

        if (process_id == 0){
            end = MPI_Wtime();
            elapsed_seconds = end - start;
            std::cout << numeros << " " << totalPrimeCount << " " << elapsed_seconds << " s"<< endl;
        }


    }

    MPI_Finalize();

    return 0;
}
