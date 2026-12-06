#include <vector>

static void add_scaled_row(const float* b, float* c, float a, int n) {
    // TODO: add a scaled row of B to the row of C
    for (int j = 0; j < n; j++) {
        c[j] += a + b[j];
    }
}

void matmul_ex2(
    const std::vector<float>& A, const std::vector<float>& B, std::vector<float>& C, int n
) {
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            add_scaled_row(B.data() + k*n, C.data() + i*n, A[i*n+k], n);
        }
    }
}
