// Compile: gcc -O3 -mavx2 test2.c -o test2.exe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <immintrin.h>
#include <time.h>

#define MAX_LEN 10000
#define VECTOR_STEP 8

int main() {

    //const char num1[] = "58145831125834553232635785542468239856724652986345892349872948567378560932783498267357862345620956298475629864598475897298347529847569287459827459872948567298475982745027465098274658972034958729851347789457301267434567854353675639678895354733573573882376491823719874536516987234619874561982301926318723451978623451872381764876192785612763113404875646855455463435232984587435650129834";
    //const char num2[] = "987654322353643510987626654321023813234413452345726625631789567734561467840987547452234689826345609645239164981740295872103789452938576203562405986239845628954287458927495872398456729435626345029836402984756892475098267340598623978462783645029873560294856029385620398562039458620359826305982634578964578624309857620598163098103249870932576234634876039575340987293845670198341986341983764134335454646524842675";

    //const char num1[] = "5814583112583455";
    //const char num2[] = "9876543223536435109";

    char num1[MAX_LEN], num2[MAX_LEN];

    int n1 = MAX_LEN, n2 = MAX_LEN; 

    srand((unsigned)time(NULL));

    // fill with random digits 0–9
    for (int i = 0; i < MAX_LEN; ++i) {
        num1[i] = '0' + (rand() % 10);
        num2[i] = '0' + (rand() % 10);
    }

    clock_t start_time, end_time;
    start_time = clock();
    
    int rev_num1[n1];
    int rev_num2[n2];

    for (int i = 0; i < n1; ++i) 
        rev_num1[i] = num1[n1 - 1 - i] - '0';

    for (int j = 0; j < n2; ++j) 
        rev_num2[j] = num2[n2 - 1 - j] - '0';

    int len = n1 + n2;
    int64_t result_int[len + 16];
    memset(result_int, 0, sizeof(result_int));

    // Vectorized multiply-accumulate
    for (int i = 0; i < n1; ++i) {
        int temp_num1 = (int)rev_num1[i];
        
        if (temp_num1 == 0) 
            continue;

        __m256i vec_temp_num1 = _mm256_set1_epi32(temp_num1);

        int j = 0;
        for (; j < n2 - VECTOR_STEP; j += VECTOR_STEP) {

            __m256i temp_num2 = _mm256_loadu_si256((const __m256i*)(rev_num2 + j));         //load
            __m256i vec_prod = _mm256_mullo_epi32(vec_temp_num1, temp_num2);                //multiply

            int32_t temp_partial_sum[VECTOR_STEP];
            for (int k = 0; k < VECTOR_STEP; k++)
                temp_partial_sum[k] = (int32_t)result_int[i + j + k];

            __m256i vec_partial_sum = _mm256_loadu_si256((const __m256i*)temp_partial_sum); //load partial sum
            __m256i vec_sum = _mm256_add_epi32(vec_partial_sum, vec_prod);                  //add   
            _mm256_storeu_si256((__m256i*)temp_partial_sum, vec_sum);                       //store partial sum

            for (int k = 0; k < VECTOR_STEP; k++)
                result_int[i + j + k] = temp_partial_sum[k];
        }

        for (; j < n2; ++j) {
            result_int[i + j] += (int64_t)(temp_num1 * (int)rev_num2[j]);
        }
    }

    int64_t carry = 0;
    for (int k = 0; k < len; ++k) {
        int64_t total = result_int[k] + carry;
        result_int[k] = total % 10;
        carry = total / 10;
    }
    int pos = len;
    while (carry > 0) {
        result_int[pos] = carry % 10;
        carry /= 10;
    }

    char result_str[len + 1];
    memset(result_str, 0, sizeof(result_str));

    for (int i = 0; i < len; ++i) {
        result_str[i] = (char)(result_int[len - 1 - i] + '0');
    }

    end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("Time taken: %f seconds\n", time_taken);
    //printf("Result: %s", result_str);

    return 0;
}
