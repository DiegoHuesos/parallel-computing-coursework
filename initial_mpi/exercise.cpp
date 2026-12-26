#include <mpi.h>
#include <iostream>
#include <string>

using namespace std;

int main (int argc, char *argv[]) {

    int num_processes = 0;
    int process_id = 0;
    int name_length = 0;
    char host_name[MPI_MAX_PROCESSOR_NAME];

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &num_processes);
    MPI_Comm_rank(MPI_COMM_WORLD, &process_id);
    MPI_Get_processor_name(host_name, &name_length);
    // Forzar a que el número de procesos sea par
    if(num_processes % 2 != 0){
        cout << "El numero de procesos debe ser par";
        MPI_Finalize();
        return 1;
    }

    int mitad = num_processes/2;
    int partner;
    int etiqueta;
    int numero_entero_a_enviar;
    int numero_entero_a_recibir;
    string mensaje;

    if(process_id < mitad){ // Si eres un proceso de los iniciales

        cout << "Hola soy proceso " << process_id << " en " << host_name << "\n";

        // Enviar un array
        partner = process_id + mitad;
        numero_entero_a_enviar = 5;
        int sendMessage[5] = {11,12,13,14,15};
        etiqueta = 100 + process_id;
        MPI_Send(&sendMessage, numero_entero_a_enviar, MPI_INT, partner, etiqueta, MPI_COMM_WORLD);
        mensaje = "   Proceso " + to_string(process_id) + " ya envie a mi partner " + to_string(partner) + " el mensaje:  \n     ";
        for(int i= 0; i<numero_entero_a_enviar; i++){
            mensaje = mensaje + to_string(sendMessage[i]) + " ";
        }
        cout << mensaje << "\n";

        //Recibe un array
        numero_entero_a_recibir = 5;
        int recMessage[5] = {0,0,0,0,0};
        etiqueta = 100 + partner;
        MPI_Status status;
        MPI_Recv(&recMessage, numero_entero_a_recibir, MPI_INT, partner, etiqueta, MPI_COMM_WORLD, &status);
        mensaje = "   Proceso " + to_string(process_id) + " ya recibi de mi partner " + to_string(partner) + " el mensaje:  \n     ";
        for(int i= 0; i<numero_entero_a_enviar; i++){
            mensaje = mensaje + to_string(recMessage[i]) + " ";
        }
        cout << mensaje << "\n";

    }else{ // Si eres un proceso de los finales

        cout << "Hola soy proceso " << process_id << " en " << host_name << "\n";

        //Recibe un array
        partner = process_id - mitad;
        numero_entero_a_recibir = 5;
        int recMessage[5] = {0,0,0,0,0};
        etiqueta = 100 + partner;
        MPI_Status status;
        MPI_Recv(&recMessage, numero_entero_a_recibir, MPI_INT, partner, etiqueta, MPI_COMM_WORLD, &status);
        mensaje = "   Proceso " + to_string(process_id) + " ya recibi de mi partner " + to_string(partner) + " el mensaje:  \n     ";
        for(int i= 0; i<numero_entero_a_recibir; i++){
            mensaje = mensaje + to_string(recMessage[i]) + " ";
        }
        cout << mensaje << "\n";

        // Enviar un array
        numero_entero_a_enviar = 5;
        int sendMessage[5] = {91,92,93,94,95};
        etiqueta = 100 + process_id;
        MPI_Send(&sendMessage, numero_entero_a_enviar, MPI_INT, partner, etiqueta, MPI_COMM_WORLD);
        mensaje = "     Proceso " + to_string(process_id) + " ya envie a mi partner " + to_string(partner) + " el mensaje:  \n     ";
        for(int i= 0; i<numero_entero_a_enviar; i++){
            mensaje = mensaje + to_string(sendMessage[i]) + " ";
        }
        cout << mensaje << "\n";
    }

    MPI_Finalize();

    return 0;
}
