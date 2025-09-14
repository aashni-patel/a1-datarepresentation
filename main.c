#include <stdio.h>
 #include <stdint.h>
 #include <string.h>
 #include <stdlib.h>
 #include "convert.c"

// ------------------
// main - The main class: runs the test cases. 
// ------------------

 int main(){

    //The file is attempted to be accessed. If it cannot be, an error message is sent. 

    FILE *test = fopen("a1_test_file.txt", "r");
    if(test == NULL ) {
        printf("Error: Could not open file\n");
        return 1; 
    }

    uint32_t testCount = 0; 
    char line[256];
    uint32_t count = 1; 
    char* output[4];
    char* passfail;
    char buffer[100]; 
    uint32_t passedTests = 0; 

    // The lines of the file are read. The lines are processed in the file as long as they do not start with a '#'. 

    while (fgets(line, sizeof(line), test) != NULL){
        line[strcspn(line, "\n")] = '\0'; 
        if(line[0] == '#' || strlen(line) == 0){  
            continue;  
        } 
        
        int pos = 0; 

    // To parse the integers and characters from the lines, they are each converted into tokens. 

        char* tempTok = strtok(line, " ");
        while(tempTok != NULL && pos < 4){
            output[pos++] = tempTok;
            tempTok = strtok(NULL, " ");
        }  
        uint32_t n = (uint32_t)atoi(output[1]); 
        int base = atoi(output[2]);

    // If the function is div_convert, then the div_convert function is run. 

        if(strcmp(output[0], "div_convert") == 0){
            testCount++;
            div_convert(n, base, buffer);

    // The div_convert results are compared to the file's. It is passed if it is accurate and failed if not. 

            if(strcmp(buffer, output[3]) == 0){
                passedTests++; 
                passfail = "PASS";
            }else{
                passfail = "FAIL";
            }
            printf("Test %u: div_convert(%u, %u) -> Expected: %s, Got: %s [%s]\n" , testCount, n, base, output[3], buffer, passfail);

    // If the function is sub_convert, then the sub_convert function is run. 

        } else if(strcmp(output[0], "sub_convert") == 0){
            testCount++;
            sub_convert(n, base, buffer);
        
    // The sub_convert results are compared to the file's. It is passed if it is accurate and failed if not. 

            if(strcmp(buffer, output[3]) == 0){
                passedTests++; 
                passfail = "PASS";
            }else{
                passfail = "FAIL";
            }
         printf("Test %u: sub_convert(%u, %u) -> Expected: %s, Got: %s [%s]\n"  , testCount, n, base, output[3], buffer, passfail);

    // It is assumed that if the other two functions were not detected, the function is print_tables. The print_tables function is run. 

        }else{
            testCount++;
            char bin[33], oct[12], hex[9];

    // The original division conversion. 

    div_convert(n, 2,  bin);
    div_convert(n, 8,  oct);
    div_convert(n, 16, hex);

    sprintf(buffer, "\nOriginal: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, n, hex);

    // The left shift by three conversions. 

    uint32_t shifted = n << 3;
    div_convert(shifted, 2,  bin);
    div_convert(shifted, 8,  oct);
    div_convert(shifted, 16, hex);
    sprintf(buffer, "\nLeft Shift by 3: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, n, hex);

    // 0xFF conversions.
    uint32_t masked = n & 0xFFu;
    div_convert(masked, 2,  bin);
    div_convert(masked, 8,  oct);
    div_convert(masked, 16, hex);
    
    sprintf(buffer, "\nAND with 0xFF: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, n, hex);


            print_tables(n);
            printf("Test %u: div_convert(%u, ) -> Expected: %s, Got: %s [%s]\n"  , testCount, n, output[3], buffer, passfail);
    
    }
        
        printf("Test %u: print_tables(%u) -> [FORMAT OUTPUT CHECK] [%s]\n"  , testCount, n, passfail);
        
        line[strcspn(line, "\n")] = '\0'; 
    }

    // The amount of tests passed versus total amount of tests is displayed. 

    printf("Summary: %u/%u tests passed", passedTests, testCount);
    fclose(test);
    return 0; 
 }   
 