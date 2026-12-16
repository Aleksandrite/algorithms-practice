#include <stdio.h>

/*
    П3 Напишите рекурсивную функцию, которая принимает целое число и проверяет является ли оно простым.
*/

bool isPrimeNum(int num, int divisor) {
    
    if (num < 2) return false;

    if (divisor == num) return true;

    if (num % divisor == 0) return false;

    return isPrimeNum(num, divisor + 1);
}

int main(void) {
    int number;
    printf("Enter a number: ");
    scanf("%d", &number);

    if (isPrimeNum(number, 2)){
        printf("%d is prime", number);
    } else {
        printf("%d isn`t prime", number);
    }
}