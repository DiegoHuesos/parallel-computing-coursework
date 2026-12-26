#include <mpi.h>
#include <iostream>

using namespace std;

int main (int argc, char *argv[]) {
   const int MASTER = 0;
   int num_processes = 0;
   int process_id = 0;
   int name_length = 0;
   char host_name[MPI_MAX_PROCESSOR_NAME];

   MPI_Init(&argc, &argv);
   MPI_Comm_size(MPI_COMM_WORLD, &num_processes);
   MPI_Comm_rank(MPI_COMM_WORLD, &process_id);
   MPI_Get_processor_name(host_name, &name_length);

   cout << "Hi from processos " << process_id << " on " << host_name << "\n";

    // Definir los partners
    // El izquierdo y el derecho
    int izq = (process_id + num_processes - 1) % num_processes;
    int der = (process_id + 1) % num_processes;

    cout  << izq << " " << process_id << " " << der << "\n";
    int mensajes[2] = {};
    int enviados[2] = {process_id, 1000 * process_id};
    MPI_Request requests[4];
    MPI_Status status[4];
    // RECIBE
    // Recibe del izq
    MPI_Irecv(&mensajes[0], 1, MPI_INT, izq, 101, MPI_COMM_WORLD, &requests[0]);
    // Recibe del der
    MPI_Irecv(&mensajes[1], 1, MPI_INT, der, 102, MPI_COMM_WORLD, &requests[1]);

    // ENVIA
    // Envia al izq
    MPI_Isend(&enviados[0], 1, MPI_INT, izq, 102, MPI_COMM_WORLD, &requests[2]);
    // Envia al der
    MPI_Isend(&enviados[1], 1, MPI_INT, der, 101, MPI_COMM_WORLD, &requests[3]);

    MPI_Waitall(4, requests, status);

    cout << "Proceso " << process_id << " recibio " << mensajes[0] << " y " << mensajes[1] << "\n";

    MPI_Finalize();

    return 0;
}
