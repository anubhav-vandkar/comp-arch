#include <stdio.h>
#include <time.h>

int main() {
    const char num1[] = "58145831125834553232635785542468239856724652986345892349872948567378560932783498267357862345620956298475629864598475897298347529847569287459827459872948567298475982745027465098274658972034958729851347789457301267434567854353675639678895354733573573882376491823719874536516987234619874561982301926318723451978623451872381764876192785612763113404875646855455463435232984587435650129834";
    const char num2[] = "987654322353643510987626654321023813234413452345726625631789567734561467840987547452234689826345609645239164981740295872103789452938576203562405986239845628954287458927495872398456729435626345029836402984756892475098267340598623978462783645029873560294856029385620398562039458620359826305982634578964578624309857620598163098103249870932576234634876039575340987293845670198341986341983764134335454646524842675";

    //const char num1[] = "5814583112583455";
    //const char num2[] = "9876543223536435109";

    int n1 = sizeof(num1) - 1; 
    int n2 = sizeof(num2) - 1; 

    clock_t start_time, end_time;
    start_time = clock();

    char rev_num1[n1 + 1];
    char rev_num2[n2 + 1];
    char result[n1 + n2 + 1];

    for (int i = 0; i < n1; i++)
        rev_num1[i] = num1[n1 - 1 - i];

    for (int i = 0; i < n2; i++)
        rev_num2[i] = num2[n2 - 1 - i];

    for (int i = 0; i < n1 + n2; i++) {
        result[i] = '0';
    }
    
    for (int i = 0; i < n1; i++){
        if(rev_num1[i] == '0') 
            continue;
        for (int j = 0; j < n2; j++){
            if(rev_num2[j] == '0') 
                continue;

            int temp = (rev_num1[i] - '0') * (rev_num2[j] - '0');
            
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

    printf("Result: %s\n", result);
    return 0;
}