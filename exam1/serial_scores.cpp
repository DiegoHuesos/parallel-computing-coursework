#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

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

    // ---- RESPUESTA ----
    long long int buenos = 0;
    long long int malos = 0;

    // Inicia el conteo del tiempo
    const clock_t begin_time = clock();

    // Cuenta los clientes buenos y malos
    for (long long int i = 0; i < numero_clientes; i++){
        if (scores_crediticios[i] <= 50){
            malos++;
        }else{
            buenos++;
        }
    }

    // Imprime el tiempo de ejecucion
    float exec_time = float( clock () - begin_time ) /  CLOCKS_PER_SEC;
    cout << "Tiempo de ejecucion: " << exec_time << " segundos" << endl;

    cout << "Malos: " << malos << "\nBuenos: " << buenos << "\n";

    // Libera la memoria
    delete[] scores_crediticios;

    return 0;
}
