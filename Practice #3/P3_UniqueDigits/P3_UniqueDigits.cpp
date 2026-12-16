#include <stdio.h>

int main(void) {
    
    long long x;
    printf("Enter a number: ");
    scanf("%lld", &x);

    long long uniqDigitsNumber = 0;
    int used = 0;
    long long divisor = 1000000000000000000LL;

    while (divisor > 0) {

        int digit = x / divisor;

        if (digit != 0 || used != 0) {
    
            int check = 1 << (digit < 0 ? -digit : digit);
    
            bool isNumUniq = (used & check) == 0;
            
            if (isNumUniq) {
                used |= check;
                uniqDigitsNumber = uniqDigitsNumber * 10 + digit;
            }
        }

        x %= divisor;
        divisor /= 10;
    }

    printf("Number with uniq digits: %lld\n", uniqDigitsNumber );

    return 0;
}
