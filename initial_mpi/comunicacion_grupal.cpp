#include <mpi.h>
#include <iostream>

using namespace std;

int main (int argc, char *argv[]) {
   int num_processes = 0;
   int process_id = 0;
   int name_length = 0;
   char host_name[MPI_MAX_PROCESSOR_NAME];
   int sender_id = 1;
    int receiver_id = 1;
   int my_message = 0;

   constexpr int N_PROCESOS = 3;
   constexpr int VECTOR_SIZE = 5;

    float data[N_PROCESOS][VECTOR_SIZE] = {  {1.0, 2.0, 3.0, 4.0, 5.0},
                                            {6.0, 7.0, 8.0, 9.0, 10.0},
                                            {11.0, 12.0, 13.0, 14.0, 15.0}};

    float received_data[VECTOR_SIZE] = {-1.0, -1.0, -1.0, -1.0, -1.0};
    float data_to_be_collected[N_PROCESOS];


    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &num_processes);
    MPI_Comm_rank(MPI_COMM_WORLD, &process_id);
    MPI_Get_processor_name(host_name, &name_length);

    /*
    cout << "Hi from processos " << process_id << " on " << host_name << "\n";
    if(process_id == sender_id){
        my_message = 8;
    }
    */

    if (num_processes != N_PROCESOS) {
        if (process_id == 0) cerr << "El numero de procesos debe ser " << N_PROCESOS << "\n";
        MPI_Finalize();
        return 1;
    }
    MPI_Scatter(&data, VECTOR_SIZE, MPI_FLOAT, &received_data, VECTOR_SIZE, MPI_FLOAT, sender_id, MPI_COMM_WORLD);
    cout << "Proceso " << process_id << " recibi " << received_data[0] << " " << received_data[1] << " " << received_data[2] << " " << received_data[3] << " " << received_data[4] << "\n";

    float average = 0.0;
    float sum = 0.0;
    for(int i = 0; i < VECTOR_SIZE; i++){
        sum += received_data[i];
    }
    average = sum / VECTOR_SIZE;

    cout << "Proceso " << process_id << " obtuvo promedio " << average << "\n";

    MPI_Gather(&average, 1, MPI_FLOAT, &data_to_be_collected, 1, MPI_FLOAT, receiver_id, MPI_COMM_WORLD);


    if(process_id == receiver_id){
        cout << "Yo recolector " << process_id << " junte " << data_to_be_collected[0] << " " << data_to_be_collected[1] << " " << data_to_be_collected[2] << "\n";
    }


    float reduction_result = 0.0;
    MPI_Reduce(&average, &reduction_result, 1, MPI_FLOAT, MPI_SUM, receiver_id, MPI_COMM_WORLD);
    if(process_id == receiver_id){
        cout << "Yo recolector (reductor) " << process_id << " obtuve suma total " << reduction_result << "\n";
    }

    MPI_Finalize();

    return 0;
}
