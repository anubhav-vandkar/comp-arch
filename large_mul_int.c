#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define MAX_LEN 10000

int main() {

    //const char num1[] = "5814583112583455";
    //const char num2[] = "987654322353643510";

    char num1[MAX_LEN], num2[MAX_LEN];

    int n1 = MAX_LEN, n2 = MAX_LEN; 

    srand((unsigned)time(NULL));

    for (int i = 0; i < MAX_LEN; ++i) {
        num1[i] = '0' + (rand() % 10);
        num2[i] = '0' + (rand() % 10);
    }

    clock_t start_time, end_time;
    start_time = clock();

    int rev_num1[n1 + 1];
    int rev_num2[n2 + 1];
    char result[n1 + n2];

    for (int i = 0; i < n1; i++) {
        rev_num1[i] = (int)(num1[n1 - 1 - i] - '0');
    }

    for (int i = 0; i < n2; i++) {
        rev_num2[i] = (int)(num2[n2 - 1 - i] - '0');
    }

    for (int i = 0; i < n1 + n2; i++) {
        result[i] = '0';
    }

    for (int i = 0; i < n1; i++){
        if(rev_num1[i] == '0') 
            continue;
        for (int j = 0; j < n2; j++){
            if(rev_num2[j] == '0') 
                continue;

            int temp = rev_num1[i] * rev_num2[j];
            
            int pos = i + j;
            while (temp > 0) {
                int sum = (result[pos] - '0') + (temp % 10);
                result[pos] = (sum % 10) + '0';
                temp = (temp / 10) + (sum / 10);
                pos++;
            }
        }
    }

    for (int i = 0; i < (n1 + n2) / 2; i++) {
        char temp = result[i];
        result[i] = result[(n1 + n2) - 1 - i];
        result[(n1 + n2) - 1 - i] = temp;
    }

    end_time = clock();
    double time_taken = ((double)(end_time - start_time))/CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);

    //printf("Result: %s\n", result);
    return 0;
}