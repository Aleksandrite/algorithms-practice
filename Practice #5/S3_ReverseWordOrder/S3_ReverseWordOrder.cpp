#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <windows.h>

/*
    С3 Дана строка как массив символов, инвертировать порядок слов в предложении. 
    Разделителями слов считать любые символы, не относящиеся к буквам и цифрам.
*/

void reverse(char str[], int left, int right) {
    while (left < right) {
        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;

        left++;
        right--;
    }
}

void reverseWords(char str[]) {
    int length = strlen(str);

    reverse(str, 0, length - 1);

    int i = 0;

    while (i < length) {

        if (!isalnum((unsigned char)str[i])) {
            i++;
            continue;
        }

        int start = i;

        while (i < length && isalnum((unsigned char)str[i])) {
            i++;
        }

        reverse(str, start, i - 1);
    }
}

int main(void) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_CTYPE, ".1251");
    char str[256];

    printf("Enter a string: ");
    if (fgets(str, sizeof(str), stdin) == NULL)
        return 1;

    str[strcspn(str, "\n")] = '\0';

    reverseWords(str);

    printf("Result: %s\n", str);

    return 0;
}