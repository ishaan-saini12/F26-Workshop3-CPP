#include <vector>

void matmul_ex1(
    const std::vector<float>& A, const std::vector<float>& B, std::vector<float>& C, int n
) {
    // TODO: reorder the loops for better memory locality
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            for (int j = 0; j < n; ++j) {
                C[i*n+j] += A[i*n+k] * B[k*n+j];
            }
        }
    }
}
