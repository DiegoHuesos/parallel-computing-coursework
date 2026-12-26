//#include <mpi.h>
#include <iostream>
#include <math.h>
#include <chrono>

using namespace std;

int main (int argc, char *argv[]) {

    int numeros = 10;
    double maxLimit;
    int primeCount;


    for(int numeros = 10; numeros < 100000000; numeros=numeros*10){
        primeCount = 0;
        auto start = std::chrono::system_clock::now();
        // start at 2 because 1 is not a prime number
        int es_primo, j;
        for (int i = 2; i <= numeros; i++) {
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
        auto end = std::chrono::system_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

        std::cout << numeros << " " << primeCount << " " << (float)duration.count()/1000000 << " s"<< endl;
    }

    return 0;
}
