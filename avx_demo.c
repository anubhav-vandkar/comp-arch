#include <immintrin.h>
#include <stdio.h>

// Example: vectorized "digit multiply" using AVX2 intrinsics
int main(void) {
    // Each byte holds one decimal digit (0–9)
    unsigned char a_digits[32] = {1,2,3,4,5,6,7,8};
    unsigned char b_digits[32] = {8,7,6,5,4,3,2,1};

    // Load 8 digits into 256-bit SIMD registers (8 × 32-bit ints or 32 × 8-bit chars)
    __m256i va = _mm256_cvtepu8_epi32(_mm_loadl_epi64((__m128i*)a_digits));
    __m256i vb = _mm256_cvtepu8_epi32(_mm_loadl_epi64((__m128i*)b_digits));

    // Multiply element-wise: 8 integers in one instruction
    __m256i vprod = _mm256_mullo_epi32(va, vb);

    // Store results
    unsigned int prod[8];
    _mm256_storeu_si256((__m256i*)prod, vprod);

    // Print results
    printf("Vectorized digit multiplication results:\n");
    for (int i = 0; i < 8; i++)
        printf("%d * %d = %u\n", a_digits[i], b_digits[i], prod[i]);

    return 0;
}
