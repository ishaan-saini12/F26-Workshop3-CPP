#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using Matrix = std::vector<float>;
using Kernel = void (*)(const Matrix&, const Matrix&, Matrix&, int);

void matmul(const Matrix& A, const Matrix& B, Matrix& C, int n) {
    for (int i = 0; i < n; ++i) {
         for (int k = 0; k < n; ++k) {
            for (int j = 0; j < n; ++j) {
                C[i*n+j] += A[i*n+k] * B[k*n+j];
            }
        }
    }
}

void matmul_ex1(const Matrix&, const Matrix&, Matrix&, int);
void matmul_ex2_scalar(const Matrix&, const Matrix&, Matrix&, int);
void matmul_ex2_simd(const Matrix&, const Matrix&, Matrix&, int);
void matmul_ex2(const Matrix&, const Matrix&, Matrix&, int);
void matmul_ex3(const Matrix&, const Matrix&, Matrix&, int);

struct Implementation {
    const char* name;
    Kernel kernel;
};

#if defined(EX1)
const std::vector<Implementation> implementations = {
    {"Naive (i-j-k)", matmul},
    {"Exercise 1", matmul_ex1}
};
#elif defined(EX2)
const std::vector<Implementation> implementations = {
    {"Scalar", matmul_ex2_scalar},
    {"SIMD enabled", matmul_ex2_simd}
};
#elif defined(EX3)
const std::vector<Implementation> implementations = {
    {"Unblocked (SIMD)", matmul_ex2},
    {"Blocked (SIMD)", matmul_ex3}
};
#else
const std::vector<Implementation> implementations = {
    {"Naive", matmul}
};
#endif

Matrix random_matrix(int n, std::mt19937& rng) {
    Matrix m(static_cast<std::size_t>(n) * n);
    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
    for (float& x : m) x = dist(rng);
    return m;
}

Matrix reference(const Matrix& A, const Matrix& B, int n) {
    Matrix C(static_cast<std::size_t>(n) * n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double sum = 0.0;
            for (int k = 0; k < n; ++k) {
                sum += static_cast<double>(A[i*n+k]) * B[k*n+j];
            }
            C[i*n+j] = static_cast<float>(sum);
        }
    }
    return C;
}

bool matches(const Matrix& actual, const Matrix& expected) {
    if (actual.size() != expected.size()) return false;
    for (std::size_t i = 0; i < actual.size(); ++i) {
        double error = std::abs(static_cast<double>(actual[i]) - expected[i]);
        if (!(error <= 1e-3 + 1e-4 * std::abs(expected[i]))) return false;
    }
    return true;
}

bool test() {
    std::mt19937 rng(42);
    for (int n : {1, 3, 16, 31, 64, 65, 129}) {
        Matrix A = random_matrix(n, rng);
        Matrix B = random_matrix(n, rng);
        Matrix expected = reference(A, B, n);

        for (const auto& impl : implementations) {
            Matrix C(expected.size(), 0.0f);
            impl.kernel(A, B, C, n);
            if (!matches(C, expected)) {
                std::cerr << "FAIL: " << impl.name << " (n = " << n << ")\n";
                return false;
            }
        }
    }
    std::cout << "Correctness tests: PASS\n";
    return true;
}

volatile double checksum;

double benchmark(Kernel kernel, const Matrix& A, const Matrix& B,
                 Matrix& C, int n, int reps) {
    using Clock = std::chrono::steady_clock;
    std::vector<double> times;
    times.reserve(reps);

    for (int r = -1; r < reps; ++r) {
        std::fill(C.begin(), C.end(), 0.0f);
        auto start = Clock::now();
        kernel(A, B, C, n);
        auto end = Clock::now();

        checksum = std::accumulate(C.begin(), C.end(), 0.0);
        if (r >= 0) {
            times.push_back(std::chrono::duration<double, std::milli>(
                end - start).count());
        }
    }

    std::sort(times.begin(), times.end());
    return (times[(reps - 1) / 2] + times[reps / 2]) / 2;
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--test") {
        return test() ? 0 : 1;
    }

    int n = 512;
    int reps = 3;
    try {
        if (argc > 1) n = std::stoi(argv[1]);
        if (argc > 2) reps = std::stoi(argv[2]);
        if (argc > 3 || n < 1 || n > 46340 || reps < 1) {
            throw std::invalid_argument("invalid arguments");
        }
    } catch (const std::exception&) {
        std::cerr << "Usage: " << argv[0] << " [n] [reps] | --test\n";
        return 1;
    }

    if (!test()) return 1;

    std::mt19937 rng(42);
    Matrix A = random_matrix(n, rng);
    Matrix B = random_matrix(n, rng);
    Matrix C(A.size(), 0.0f);
    Matrix expected;
    double baseline = 0.0;

    std::cout << "n = " << n << ", repetitions = " << reps << '\n';
#if defined(EX3)
    std::cout << "Block size = " << BLOCK_SIZE << '\n';
#endif
    for (std::size_t i = 0; i < implementations.size(); ++i) {
        const auto& impl = implementations[i];
        double ms = benchmark(impl.kernel, A, B, C, n, reps);

        if (i == 0) {
            baseline = ms;
            expected = C;
        } else if (!matches(C, expected)) {
            std::cerr << "FAIL: benchmark results differ for " << impl.name << '\n';
            return 1;
        }

        std::cout << std::left << std::setw(18) << impl.name
                  << std::right << std::fixed << std::setprecision(3)
                  << std::setw(10) << ms << " ms";
        if (implementations.size() > 1 && ms > 0.0) {
            std::cout << "  (" << std::setprecision(2)
                      << baseline / ms << "x)";
        }
        std::cout << '\n';
    }
}
