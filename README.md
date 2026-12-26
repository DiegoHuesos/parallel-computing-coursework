# C++ Parallel Computing Coursework

C++ exercises from a parallel computing class. The OpenMP examples divide array operations among threads that share memory. The MPI examples exchange messages between processes and compare a distributed prime count with a serial reference.

## How parallelism works

These exercises use **C++** for the programs and **OpenMP** for shared-memory parallelism. OpenMP is an API of compiler directives and runtime functions. GCC’s `-fopenmp` flag enables the directives and links the OpenMP runtime. Threads in a team run inside one process and can access shared arrays. [OpenMP overview](https://www.openmp.org/about/)

- **Thread teams.** `omp_set_num_threads(4)` requests four threads for a subsequent parallel region. `omp_get_num_threads()` reports the team that actually exists, and `omp_get_thread_num()` gives the calling thread’s ID within that team.
- **Synchronization.** In `hello_omp.cpp`, `master` lets the primary thread announce the team size. A `barrier` makes the team wait for that announcement, and `critical` lets one thread at a time print a complete greeting.
- **Loop scheduling.** In `pragma_for.cpp`, `parallel for schedule(static, 25)` distributes chunks of 25 iterations among the team in round-robin order. Each iteration writes to its own result slots. Once the loop finishes, the program reports and validates the results in index order.
- **Reductions.** In `principal.cpp`, each thread accumulates its share of the array with `suma += c[i]`. At the end of the loop, OpenMP adds the partial sums. Separate reductions find the minimum and check whether the array contains 4.
- **Message passing.** MPI gives each process its own memory and a numeric ID called a rank. In the prime counter, rank `r` tests candidates starting at `2 + r` and advances by the number of processes. Each candidate belongs to exactly one rank. `MPI_Reduce` adds the local counts and returns the total to rank 0.

## Build and run the OpenMP examples

Use GCC with OpenMP support, such as MinGW-w64 on Windows. From the repository root, run these commands in PowerShell.

~~~powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Wall -Wextra -fopenmp 'C++/hello_omp.cpp' -o build/hello_omp.exe
if ($LASTEXITCODE -ne 0) { throw 'hello_omp build failed' }
g++ -std=c++17 -Wall -Wextra -fopenmp 'C++/pragma_for.cpp' -o build/pragma_for.exe
if ($LASTEXITCODE -ne 0) { throw 'pragma_for build failed' }

.\build\hello_omp.exe
.\build\pragma_for.exe
~~~

Expect one greeting per active thread and a final `Verified all 100 sums.` message from the loop example. Greeting order can vary. With four threads, the loop assigns indices 0–24 to thread 0, 25–49 to thread 1, 50–74 to thread 2, and 75–99 to thread 3.

### Run the array-sum experiment

From the same PowerShell session, build both programs and set the maximum team size to four.

~~~powershell
g++ -std=c++17 -O2 -fopenmp C++/principal.cpp -o build/principal.exe
g++ -std=c++17 -O2 -fopenmp C++/parallel_array_sum.cpp -o build/parallel_array_sum.exe
$env:OMP_NUM_THREADS = '4'
$env:OMP_DYNAMIC = 'FALSE'
.\build\principal.exe
.\build\parallel_array_sum.exe 10003 64 1
~~~

The benchmark takes an array length, a static chunk size and a team mode (`1` for the maximum, `2` for half, `3` for one thread). It times three elementwise additions of `a[i] = b[i] = i`, then checks each result. Each CSV row reports mean time in seconds, actual threads, chunk size and checksum. The expected checksum is `N × (N − 1)`.

To compare all three team sizes across nine chunk sizes, run the following in Git Bash from the repository root. The script defaults to one million elements when the length is omitted.

~~~bash
OMP_NUM_THREADS=4 OMP_DYNAMIC=FALSE bash C++/experimento.sh 10003 ./build/parallel_array_sum.exe
~~~

## Build and run the prime counters

On Windows, install the Microsoft MPI runtime and SDK and the Visual Studio C++ build tools. From an **x64 Native Tools Command Prompt** at the repository root, run the serial reference and the MPI version.

~~~bat
if not exist build mkdir build
cl /nologo /EHsc /O2 /std:c++17 /utf-8 initial_mpi\primes.cpp /Fo:build\primes.obj /Fe:build\primes.exe
cl /nologo /EHsc /O2 /std:c++17 /utf-8 /I"%MSMPI_INC%" initial_mpi\primes_parallel.cpp /Fo:build\primes_parallel.obj /Fe:build\primes_parallel.exe /link /LIBPATH:"%MSMPI_LIB64%" msmpi.lib
build\primes.exe
mpiexec -n 4 build\primes_parallel.exe
~~~

On Linux with GCC and an MPI implementation such as Open MPI, use its compiler wrapper and launcher.

~~~bash
mkdir -p build
g++ -std=c++17 -O2 initial_mpi/primes.cpp -o build/primes
mpic++ -std=c++17 -O2 initial_mpi/primes_parallel.cpp -o build/primes_parallel
./build/primes
mpiexec -n 4 ./build/primes_parallel
~~~

Both programs print the inclusive upper limit, prime count and elapsed seconds. Change `-n` to compare the same problem across process counts.

## Verified results

| Exercise | Windows runs | Result |
| --- | --- | --- |
| Prime counting | Serial and Microsoft MPI with 1, 2 and 4 processes | For limits 10 through 10,000,000 in powers of ten, every run returned 4, 25, 168, 1,229, 9,592, 78,498 and 664,579 primes, respectively. |
| OpenMP reductions | 1, 2 and 4 threads | Every run printed `Suma: 10100`, `Minimo: 2` and `Encontrado: 1`. |
| Elementwise sum | 10,003 elements, 1, 2 and 4 threads, nine chunk sizes | All 27 configurations passed the element checks and returned the same checksum, 100,050,006. |

## Course slides

The original course materials are in Spanish, listed in course order.

| PDF | Topic |
| --- | --- |
| [0. Temario](Slides/0_Temario.pdf) | Course syllabus |
| [1. Introducción y arquitecturas paralelas](Slides/1_Introduccion%20y%20arquitecturas%20paralelas.pdf) | Introduction to parallel architectures |
| [2. OpenMP](Slides/2_OpenMP.pdf) | Shared-memory programming with OpenMP |
| [3. Proyecto de apertura](Slides/3_ProyectoApertura2023.pdf) | Opening project, 2023 |
| [4. MPI](Slides/4_MPI.pdf) | Message passing with MPI |
| [5. Despliegue de un modelo de machine learning](Slides/5_DespliegueModeloMachineLearning.pdf) | Machine learning model deployment |
| [6. Proyecto de clausura](Slides/6_Proyecto%20Clausura%202023.pdf) | Closing project, 2023 |
| [7. CUDA y GPUs](Slides/7_CUDA-GPUs.pdf) | GPU programming with CUDA |

## Repository files

| File | Purpose |
| --- | --- |
| [`C++/arguments.cpp`](C%2B%2B/arguments.cpp) | Prints command-line arguments using `argc` and `argv`. |
| [`C++/hola_mundo.cpp`](C%2B%2B/hola_mundo.cpp) | Explores pointers, addresses, and stack and heap arrays. Its stack array is read before initialization, so those printed values are unreliable. |
| [`C++/matrix.cpp`](C%2B%2B/matrix.cpp) | Starter file with an empty `main`. |
| [`C++/matriz.cpp`](C%2B%2B/matriz.cpp) | Allocates a 2 × 4 matrix row by row, prints addresses, and releases the allocated memory. |
| [`C++/threads_omp.cpp`](C%2B%2B/threads_omp.cpp) | Shows how requesting four threads changes the maximum team size while the code outside a parallel region continues to run on one thread. |
| [`C++/hello_omp.cpp`](C%2B%2B/hello_omp.cpp) | Starts an OpenMP team and prints one synchronized greeting per thread. |
| [`C++/pragma_for.cpp`](C%2B%2B/pragma_for.cpp) | Adds two arrays, prints the thread assignment for each index, and checks all 100 sums. |
| [`C++/principal.cpp`](C%2B%2B/principal.cpp) | Demonstrates sum, minimum and logical OR reductions. |
| [`C++/parallel_array_sum.cpp`](C%2B%2B/parallel_array_sum.cpp) and [`C++/experimento.sh`](C%2B%2B/experimento.sh) | Benchmark and Bash driver for comparing array sums across team and chunk sizes. |
| [`initial_mpi/primes.cpp`](initial_mpi/primes.cpp) and [`primes_parallel.cpp`](initial_mpi/primes_parallel.cpp) | Serial trial division and the same count distributed across MPI ranks. |
| [`initial_mpi/mpi_hello_world.cpp`](initial_mpi/mpi_hello_world.cpp) | Prints a greeting with rank and host information. |
| [`initial_mpi/unico.cpp`](initial_mpi/unico.cpp) | Sends five integers from rank 0 to rank 1. Run with two processes. |
| [`initial_mpi/receiver.cpp`](initial_mpi/receiver.cpp) and [`sender.cpp`](initial_mpi/sender.cpp) | Run both executables in one MPI job, with the receiver as rank 0: `mpiexec -n 1 receiver.exe : -n 1 sender.exe`. |
| [`initial_mpi/exercise.cpp`](initial_mpi/exercise.cpp) | Pairs ranks from opposite halves of an even-sized group to exchange arrays. |
| [`initial_mpi/partners_no_bloqueante.cpp`](initial_mpi/partners_no_bloqueante.cpp) | Exchanges messages with both neighbors in a ring using nonblocking sends and receives. |
| [`initial_mpi/comunicacion_grupal.cpp`](initial_mpi/comunicacion_grupal.cpp) | Scatters three rows across exactly three processes, gathers their means (3, 8, 13) and reduces them to 24. |
| [`C++/hello_omp`](C%2B%2B/hello_omp), [`C++/hola_mundo`](C%2B%2B/hola_mundo), and [`C++/pragma_for`](C%2B%2B/pragma_for) | Previously built ELF executables. Use the build commands above to run the current source on Windows. |
| [`C++/pruebas.sh`](C%2B%2B/pruebas.sh) | Empty shell script. |
| [`C++/.vscode/settings.json`](C%2B%2B/.vscode/settings.json) | Associates the `iostream` header with C++ in VS Code. |
| [`C++/.vscode/tasks.json`](C%2B%2B/.vscode/tasks.json) | Builds the active source file with `/usr/bin/g++` and `-fopenmp` on Linux. |
| [`LICENSE`](LICENSE) | MIT license terms. |
| [`README.md`](README.md) | Project overview, build instructions, and file index. |
