#include <stdio.h>

int main(void) {
    
    int area;
    
    printf("Enter the area of a rectangle: ");
    scanf("%d", &area);

    for (int a = 1; a <= area / a; a++) {
        if (area % a == 0) {
            printf("a = %d, b = %d \n", a, area / a);
        }
    }
    return 0;
}