#include <mpi.h>
#include <iostream>

//mpiexec -n 1 .\receiver : -n 1 .\sender

using namespace std;

int main (int argc, char *argv[]) {
   const int MASTER = 0;
   int num_processes = 0;
   int process_id = 0;
   int name_length = 0;
   char host_name[MPI_MAX_PROCESSOR_NAME];

   int mensaje[5] = {11,12,13,14,15};
   int etiqueta = 101;
   int partner = 0;

   MPI_Init(&argc, &argv);
   MPI_Comm_size(MPI_COMM_WORLD, &num_processes);
   MPI_Comm_rank(MPI_COMM_WORLD, &process_id);
   MPI_Get_processor_name(host_name, &name_length);

   cout << "Hi from processos " << process_id << " on " << host_name << "\n";

   MPI_Send(&mensaje, 5, MPI_INT, partner, etiqueta, MPI_COMM_WORLD);
   cout << "Soy el emisor " << process_id << " en " << host_name << "y ya envié mism mensjaes. \n";

   MPI_Finalize();

   return 0;
}
