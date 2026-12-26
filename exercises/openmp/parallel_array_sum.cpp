#include <algorithm>
#include <charconv>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <string_view>
#include <vector>
#include <omp.h>

bool positive_int(std::string_view text, int& value) {
    const char* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    return parsed.ec == std::errc{} && parsed.ptr == end && value > 0;
}

int main(int argc, char** argv) {
    int size, chunk, mode;
    if (argc != 4 || !positive_int(argv[1], size) || !positive_int(argv[2], chunk)
            || !positive_int(argv[3], mode) || mode > 3) {
        std::cerr << "Usage: parallel_array_sum SIZE CHUNK MODE (1=max, 2=half, 3=one thread)\n";
        return 1;
    }

    const int requested = mode == 3 ? 1 : std::max(1, omp_get_max_threads() / mode);
    std::vector<std::uint32_t> a(size), b(size), c(size);
    std::iota(a.begin(), a.end(), 0u);
    std::iota(b.begin(), b.end(), 0u);

    constexpr int trials = 3;
    double elapsed = 0;
    int actual_threads = 0;
    for (int trial = 0; trial < trials; ++trial) {
        const double start = omp_get_wtime();
        #pragma omp parallel num_threads(requested)
        {
            #pragma omp master
            actual_threads = omp_get_num_threads();
            #pragma omp for schedule(static, chunk)
            for (int i = 0; i < size; ++i)
                c[i] = a[i] + b[i];
        }
        elapsed += omp_get_wtime() - start;
    }

    std::uint64_t checksum = 0;
    for (int i = 0; i < size; ++i) {
        if (c[i] != 2u * i) {
            std::cerr << "Unexpected sum at index " << i << '\n';
            return 1;
        }
        checksum += c[i];
    }
    std::cout << elapsed / trials << ',' << actual_threads << ',' << chunk << ',' << checksum << '\n';
}
