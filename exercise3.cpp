#include <algorithm>
#include <vector>

#ifndef BLOCK_SIZE
#define BLOCK_SIZE 64
#endif

static_assert(BLOCK_SIZE > 0 && BLOCK_SIZE <= 46340);

static inline void add_scaled_row(const float* b, float* c, float a, int n) {
    for (int j = 0; j < n; ++j) {
        c[j] += a * b[j];
    }
}

void matmul_ex3(
    const std::vector<float>& A, const std::vector<float>& B, std::vector<float>& C, int n
) {
    const int block = BLOCK_SIZE;

    for (int ii = 0; ii < n; ii += block) {
        for (int kk = 0; kk < n; kk += block) {
            // TODO: loop over i and k within the block and call add_scaled_row
            for (int i = ii; i < std::min(ii+block,n); ++i) {
                for (int k = kk; k < std::min(kk+block,n); ++k) {
                    add_scaled_row(B.data() + k*n, C.data() + i*n, A[i*n+k] , n);
                }
            }
        }
    }
}
