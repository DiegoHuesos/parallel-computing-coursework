# Parallel and Cloud Computing Coursework at ITAM

How do you divide a calculation among threads, processes or GPU kernels and check that the answer is still correct? In ITAM’s Parallel and Cloud Computing course, I explored that question with C++ and Python. This repository contains the exercises, exam work and eight sets of slides, including a separate exercise on serving a trained model with Flask.

## Course projects

Isaías Jesús García Moreno and I built two projects for the course. Both repositories include the code, data and analysis.

| Project | How we divided the work |
| --- | --- |
| [K-means with OpenMP](https://github.com/DiegoHuesos/cpp-openmp-kmeans-project) | Threads assign two-dimensional points to clusters. We compare the parallel implementation with a serial baseline. |
| [Word count with MPI](https://github.com/DiegoHuesos/cpp-mpi-word-count-project) | Six processes each count words in one book. We compare their results with a single process counting all six books. |

## Explore the coursework

| Material | What it demonstrates |
| --- | --- |
| [C++ basics](exercises/cpp-basics/) | Command-line arguments, pointers and matrix allocation. |
| [OpenMP exercises](exercises/openmp/) | Threads share arrays. Loop scheduling assigns chunks of work, and reductions combine each thread’s partial result. |
| [MPI exercises](exercises/mpi/) | Processes exchange messages. In the prime counter, each rank tests different candidates and rank 0 combines the counts with `MPI_Reduce`. |
| [CUDA workbook](exercises/cuda/Numba.ipynb) | Numba kernels use thread and block indices, transfer arrays between host and device, multiply matrices and filter images. The last filter is the final exam exercise. |
| [First exam](exams/credit-score-classification/) | Three C++ programs classify 100 million credit scores using a serial loop, an OpenMP reduction and dynamic scheduling. |
| [Flask model deployment](flask-model-deployment/) | A web form and a JSON API call the same logistic regression model, trained on 20 labeled heart-rate examples. |

## Run from a clean clone

~~~sh
git clone https://github.com/DiegoHuesos/parallel-computing-coursework.git
cd parallel-computing-coursework
~~~

Run the commands from the repository root. Expand the exercise you want to try.

<details>
<summary><strong>C++ and OpenMP · Windows PowerShell</strong></summary>

Use MinGW-w64 GCC with OpenMP support. This builds the argument example and four thread, loop and reduction exercises.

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

The loop example prints `Verified all 100 sums.` The reductions return a sum of **10,100**, a minimum of **2** and a match for the value **4**.

The array benchmark takes a length, chunk size and team mode (1 = maximum threads, 2 = half, 3 = one). Its CSV output records mean time over three runs, actual threads, chunk size and checksum. Run the sweep from Git Bash after building the executable.

~~~bash
OMP_NUM_THREADS=4 OMP_DYNAMIC=FALSE bash exercises/openmp/experimento.sh 10003 ./build/parallel_array_sum.exe
~~~

All 27 configurations returned the same checksum of **100,050,006** for 10,003 elements.

</details>

<details>
<summary><strong>MPI prime counting · Windows or Linux</strong></summary>

The serial and MPI programs print the upper limit, prime count and elapsed seconds. The serial run and MPI runs with 1, 2 and 4 processes all found **664,579** primes up to ten million.

**Windows.** Install the Microsoft MPI runtime and SDK and Visual Studio C++ Build Tools. Run these commands in an **x64 Native Tools Command Prompt**.

~~~bat
if not exist build mkdir build
cl /nologo /EHsc /O2 /std:c++17 /utf-8 exercises\mpi\primes.cpp /Fo:build\primes.obj /Fe:build\primes.exe
cl /nologo /EHsc /O2 /std:c++17 /utf-8 /I"%MSMPI_INC%" exercises\mpi\primes_parallel.cpp /Fo:build\primes_parallel.obj /Fe:build\primes_parallel.exe /link /LIBPATH:"%MSMPI_LIB64%" msmpi.lib
build\primes.exe
mpiexec -n 4 build\primes_parallel.exe
~~~

**Linux.** Use GCC and Open MPI. The launcher allows four processes to share the available cores on a smaller machine.

~~~bash
mkdir -p build
g++ -std=c++17 -O2 exercises/mpi/primes.cpp -o build/primes
mpic++ -std=c++17 -O2 exercises/mpi/primes_parallel.cpp -o build/primes_parallel
./build/primes
mpiexec --oversubscribe -n 4 ./build/primes_parallel
~~~

</details>

<details>
<summary><strong>First exam · Windows PowerShell</strong></summary>

Use MinGW-w64 GCC. Each program uses about 400 MB of memory to classify the same sample. The first OpenMP version counts scores at or below 50 and derives the remaining count. The second counts both groups using chunks of 100.

~~~powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -O2 exams/credit-score-classification/serial_scores.cpp -o build/serial_scores.exe
.\build\serial_scores.exe
foreach ($name in 'parallel_scores','dynamic_schedule_scores') {
    g++ -std=c++17 -O2 -fopenmp "exams/credit-score-classification/$name.cpp" -o "build/$name.exe"
    & ".\build\$name.exe"
}
~~~

With seed 42 and MinGW-w64 GCC 12.1, all three counted **50,052,345** scores at or below 50 and **49,947,655** above 50. The generated sample can vary across C runtimes.

</details>

<details>
<summary><strong>CUDA workbook · Jupyter and Numba</strong></summary>

Open the [original notebook](exercises/cuda/Numba.ipynb) on GitHub to see the saved outputs. To run cells interactively, use Jupyter with CUDA-enabled Numba, NumPy, Matplotlib and scikit-image. Keep the [final exam image](exercises/cuda/input.png) beside the notebook.

The CUDA simulator verified thread indexing and doubling, both vector-addition kernels and both image filters on test arrays. A full run on a physical GPU is unverified. The archived outputs include an interrupted timing run and a failed eagle-image download. The matrix example uses the legacy `np.float` alias and allocates 32 × 12 elements for an expected 32 × 48 result.

</details>

<details>
<summary><strong>Flask model deployment · Windows PowerShell</strong></summary>

Use Python 3.13. The training script uses a fixed 70/30 train/test split and writes the model beside the app. Its labels are part of a classroom exercise and have no clinical validation.

~~~powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r flask-model-deployment/requirements.txt
.\.venv\Scripts\python.exe flask-model-deployment/creacion_modelo.py
.\.venv\Scripts\python.exe flask-model-deployment/app.py
~~~

Open `http://127.0.0.1:8080/` to load the form. It submits to `POST /clasificaweb`. To try `POST /clasificaapi`, run the client in a second PowerShell window at the repository root.

~~~powershell
.\.venv\Scripts\python.exe flask-model-deployment/realiza_solicitud.py
~~~

The client sends `{"frecuencia": 100}` and prints `Sano-`. The form returns `Sano` for 70 and `Taquicardia` for 180. The JSON endpoint appends a hyphen to each label.

</details>

## Course slides

The original PDFs are in Spanish.

1. [Syllabus](slides/0_Temario.pdf)
2. [Introduction and parallel architectures](slides/1_Introduccion%20y%20arquitecturas%20paralelas.pdf)
3. [OpenMP](slides/2_OpenMP.pdf)
4. [Opening project](slides/3_ProyectoApertura2023.pdf)
5. [MPI](slides/4_MPI.pdf)
6. [Machine learning model deployment](slides/5_DespliegueModeloMachineLearning.pdf)
7. [Closing project](slides/6_Proyecto%20Clausura%202023.pdf)
8. [CUDA and GPUs](slides/7_CUDA-GPUs.pdf) · [Companion workbook](exercises/cuda/Numba.ipynb)
