#include <stdint.h>
#include <stdio.h>    
#include <string.h>   

// ------------------
// digit_to_char - converts digits into characters. 
// ------------------

static char digit_to_char(int d) {
    return (d < 10) ? (char)('0' + d) : (char)('A' + (d - 10));
}

// ------------------
// div_convert — division/remainder method
// ------------------

void div_convert(uint32_t n, int base, char* out)
{
    //If the base number is below a two or above sixteen, return an empty string. 

    if (base < 2 || base > 16) {
        out[0] = '\0';
        return;
    }

    // If n = 0, return 0. 

    if (n == 0) {
        out[0] = '0';
        out[1] = '\0';
        return;
    }

    // If the base is bigger than the n value, the only value in out will be the n value. 

    if (n < (uint32_t)base) {
        out[0] = digit_to_char((int)n); 
        out[1] = '\0';
        return;
    }

    // A temporary buffer that stores the values in reverse. 

    char tmp[33];     
    int  pos = 0;
    while (n > 0) {
        int rem = (int)(n % (uint32_t)base);
        char digit = digit_to_char(rem);
        tmp[pos++] = digit;       
        n /= (uint32_t)base;      
    }

    // The string is reversed, and the string is terminated. 

    for (int i = 0; i < pos; i++) {
        out[i] = tmp[pos - 1 - i];
    }
    out[pos] = '\0';
}
// ------------------
// sub_convert — subtraction-of-powers method
// ------------------
void sub_convert(uint32_t n, int base, char* out)
{
    //If the base number is below a two or above sixteen, return an empty string. 

    if (base < 2 || base > 16) {
        out[0] = '\0';
        return;
    }

    // If n = 0, return 0. 

    if (n == 0) {
        out[0] = '0';
        out[1] = '\0';
        return;
    }

    // The largest power that can go into n is calculated. 

    uint64_t power = 1;
    while (power <= n / (uint64_t)base) {
        power *= (uint64_t)base;
    }

    //The largest power is subtracted from n that is possible, and the process repeats until n = 0. 

    int pos = 0;
    while (power > 0) {
        int digit = (int)(n / power);                  
        out[pos++] = digit_to_char(digit);             
        n -= (uint32_t)digit * power;                  
        power /= (uint64_t)base;                       
    }

    out[pos] = '\0';
}

// ------------------
// print_tables — uses div_convert; prints EXACT format
// ------------------
void print_tables(uint32_t n)
{
    char bin[33], oct[12], hex[9];

    // The original division conversion. 

    div_convert(n, 2,  bin);
    div_convert(n, 8,  oct);
    div_convert(n, 16, hex);
    printf("\nOriginal: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, n, hex);

    // The left shift by three conversions. 

    uint32_t shifted = n << 3;
    div_convert(shifted, 2,  bin);
    div_convert(shifted, 8,  oct);
    div_convert(shifted, 16, hex);
    printf("Left Shift by 3: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, shifted, hex);

    // 0xFF conversions.
    uint32_t masked = n & 0xFFu;
    div_convert(masked, 2,  bin);
    div_convert(masked, 8,  oct);
    div_convert(masked, 16, hex);
    printf("AND with 0xFF: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, masked, hex);
}
