#include <mpi.h>
#include <stdio.h>
#include <iostream>

int main(int argc, char** argv) {
    // Initialize the MPI environmentcd
    MPI_Init(NULL, NULL);

    // Get the number of processes
    int num_processes;
    MPI_Comm_size(MPI_COMM_WORLD, &num_processes); // Cantidad de procesos/hilos que se van a ejecutar

    // Get the rank of the process
    int processor_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &processor_rank); // Id del hilo/proceso

    // Get the name of the processor
    char processor_name[MPI_MAX_PROCESSOR_NAME];
    int name_len;
    MPI_Get_processor_name(processor_name, &name_len);

    // Print off a hello world message
    printf("Hello world from processor %s, rank %d out of %d processors\n",
        processor_name, processor_rank, num_processes);

    if (processor_rank == 0) // MASTER
      std::cout << "MASTER: The number of MPI processes is " << num_processes << "\n";

    // Finalize the MPI environment.
    MPI_Finalize();
}
