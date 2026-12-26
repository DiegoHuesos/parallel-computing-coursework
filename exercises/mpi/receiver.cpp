#include <mpi.h>
#include <iostream>

using namespace std;

int main (int argc, char *argv[]) {
   const int MASTER = 0;
   int num_processes = 0;
   int process_id = 0;
   int name_length = 0;
   char host_name[MPI_MAX_PROCESSOR_NAME];
   int mensaje[5];
   int etiqueta = 101;
   int partner = 1;
   MPI_Status status;

   MPI_Init(&argc, &argv);
   MPI_Comm_size(MPI_COMM_WORLD, &num_processes);
   MPI_Comm_rank(MPI_COMM_WORLD, &process_id);
   MPI_Get_processor_name(host_name, &name_length);
   //Comunicación bloqueante, se espera a que el proceso 1 envíe un mensaje
   MPI_Recv(&mensaje, 5, MPI_INT, partner, etiqueta, MPI_COMM_WORLD, &status);
   cout << "Recibí un mensaje: " << "\n";
   for (int i = 0; i < 5; i++)
   {
      cout << "Soy proceso " << process_id << " y ya recibí el mensaje:  " << mensaje[i] << "\n";
   }


   cout << "Soy el receptor " << process_id << " en " << host_name << "\n";

   MPI_Finalize();

   return 0;
}
