# Parallel and Cloud Computing Coursework at ITAM

Exercises, the first exam and lecture slides from ITAM’s Parallel and Cloud Computing course. The OpenMP exercises split work among threads in shared memory. The MPI exercises use messages to combine results from processes with separate memory.

## Course projects

Isaías Jesús García Moreno and I developed two projects for the course. Each repository contains the implementations, data and analysis.

| Project | Experiment |
| --- | --- |
| [1. K-means with OpenMP](https://github.com/DiegoHuesos/cpp-openmp-kmeans-project) | Compare serial and multithreaded clustering on the same two-dimensional data. |
| [2. Word count with MPI](https://github.com/DiegoHuesos/cpp-mpi-word-count-project) | Count words in six books sequentially, then assign one book to each MPI process. |

## Explore the coursework

| Folder | What to try |
| --- | --- |
| [C++ basics](exercises/cpp-basics/) | Pass command-line arguments, inspect pointers and allocate a matrix. |
| [OpenMP](exercises/openmp/) | Start a thread team, distribute loop iterations and compare reductions and chunk sizes. |
| [MPI](exercises/mpi/) | Exchange messages between neighbors, try scatter/gather and compare serial and distributed prime counts. |
| [CUDA and GPUs](exercises/cuda/Numba.ipynb) | Explore thread and block indices, host/device transfers, matrix multiplication and image filters in the original Numba workbook. |
| [First exam](exams/credit-score-classification/) | Compare three ways to count credit scores in the same sample of 100 million. |
| [Flask model deployment](flask-model-deployment/) | Train a classifier and call it from a web form or JSON client. |
| [Course slides](slides/) | Eight original course PDFs in Spanish, linked below. |

## Run from a clean clone

~~~sh
git clone https://github.com/DiegoHuesos/parallel-computing-coursework.git
cd parallel-computing-coursework
~~~

Run each example from the repository root. Only the MPI examples need an MPI runtime. The Flask exercise has its own Python dependencies.

The [CUDA workbook](exercises/cuda/Numba.ipynb) can be read on GitHub with its original cell outputs. For interactive use, open it in Jupyter with a CUDA-enabled Numba environment, NumPy, Matplotlib and scikit-image. Keep the [final exam image](exercises/cuda/input.png) beside the notebook. The workbook preserves the original interrupted timing run and failed eagle-image download. The matrix example uses the legacy NumPy alias `np.float` and allocates a 32 × 12 output for a 32 × 48 result.

### C++ and OpenMP

On Windows, use PowerShell and MinGW-w64 GCC with OpenMP support.

~~~powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -O2 exercises/cpp-basics/arguments.cpp -o build/arguments.exe
.\build\arguments.exe hello
$env:OMP_NUM_THREADS = '4'
$env:OMP_DYNAMIC = 'FALSE'
foreach ($name in 'hello_omp','pragma_for','principal','parallel_array_sum') {
    g++ -std=c++17 -O2 -fopenmp "exercises/openmp/$name.cpp" -o "build/$name.exe"
}
.\build\hello_omp.exe
.\build\pragma_for.exe
.\build\principal.exe
.\build\parallel_array_sum.exe 10003 64 1
~~~

Expect one greeting per thread, `Verified all 100 sums.` from the loop example, and `10100`, `2` and `1` from the sum, minimum and logical OR reductions. The benchmark takes an array length, chunk size and team mode (1 = maximum threads, 2 = half, 3 = one). It reports mean seconds over three runs, actual threads, chunk size and checksum. For 10,003 elements the checksum is 100,050,006.

To compare all 27 combinations of team and chunk size, run this from Git Bash after the PowerShell build.

~~~bash
OMP_NUM_THREADS=4 OMP_DYNAMIC=FALSE bash exercises/openmp/experimento.sh 10003 ./build/parallel_array_sum.exe
~~~

### MPI prime counting

Each MPI rank tests a different set of candidates. Rank 0 adds their counts with `MPI_Reduce`. Both versions print the upper limit, number of primes and elapsed seconds. For ten million the serial version and MPI with 1, 2 and 4 processes return **664,579**.

**Windows:** Install the Microsoft MPI runtime and SDK plus Visual Studio C++ Build Tools. Open an **x64 Native Tools Command Prompt** at the repository root.

~~~bat
if not exist build mkdir build
cl /nologo /EHsc /O2 /std:c++17 /utf-8 exercises\mpi\primes.cpp /Fo:build\primes.obj /Fe:build\primes.exe
cl /nologo /EHsc /O2 /std:c++17 /utf-8 /I"%MSMPI_INC%" exercises\mpi\primes_parallel.cpp /Fo:build\primes_parallel.obj /Fe:build\primes_parallel.exe /link /LIBPATH:"%MSMPI_LIB64%" msmpi.lib
build\primes.exe
mpiexec -n 4 build\primes_parallel.exe
~~~

**Linux:** Use GCC and Open MPI. The example allows four processes to share the available cores so it also runs on smaller machines.

~~~bash
mkdir -p build
g++ -std=c++17 -O2 exercises/mpi/primes.cpp -o build/primes
mpic++ -std=c++17 -O2 exercises/mpi/primes_parallel.cpp -o build/primes_parallel
./build/primes
mpiexec --oversubscribe -n 4 ./build/primes_parallel
~~~

### First exam

The serial baseline and both OpenMP variants count scores at or below 50 and above 50. The single-counter reduction derives the upper count from the total. The dynamically scheduled version counts both groups in chunks of 100. In PowerShell, with the same compiler as above:

~~~powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -O2 exams/credit-score-classification/serial_scores.cpp -o build/serial_scores.exe
.\build\serial_scores.exe
foreach ($name in 'parallel_scores','dynamic_schedule_scores') {
    g++ -std=c++17 -O2 -fopenmp "exams/credit-score-classification/$name.cpp" -o "build/$name.exe"
    & ".\build\$name.exe"
}
~~~

Each program uses about 400 MB for the scores. With seed 42 and MinGW-w64 GCC 12.1 on Windows, all three counted **50,052,345** lower scores and **49,947,655** upper scores. Other C runtimes can generate a different sequence with the same seed.

### Flask model deployment

The training script fits logistic regression to 20 labeled heart-rate examples using a fixed 70/30 train/test split. The Spanish labels illustrate model deployment and have no clinical validation. From PowerShell with Python 3.13:

~~~powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r flask-model-deployment/requirements.txt
.\.venv\Scripts\python.exe flask-model-deployment/creacion_modelo.py
.\.venv\Scripts\python.exe flask-model-deployment/app.py
~~~

Open `http://127.0.0.1:8080/` to load the form (`GET /`). Submitting it calls `POST /clasificaweb`. For the JSON endpoint (`POST /clasificaapi`), run the example client from a second PowerShell window at the repository root:

~~~powershell
.\.venv\Scripts\python.exe flask-model-deployment/realiza_solicitud.py
~~~

The client sends `{"frecuencia": 100}` and prints `Sano-`. The form shows `Sano` for 70 and `Taquicardia` for 180. The API appends a hyphen to each label.

## Course slides

1. [Syllabus](slides/0_Temario.pdf)
2. [Introduction and parallel architectures](slides/1_Introduccion%20y%20arquitecturas%20paralelas.pdf)
3. [OpenMP](slides/2_OpenMP.pdf)
4. [Opening project](slides/3_ProyectoApertura2023.pdf)
5. [MPI](slides/4_MPI.pdf)
6. [Machine learning model deployment](slides/5_DespliegueModeloMachineLearning.pdf)
7. [Closing project](slides/6_Proyecto%20Clausura%202023.pdf)
8. [CUDA and GPUs](slides/7_CUDA-GPUs.pdf) · [Companion workbook](exercises/cuda/Numba.ipynb)
