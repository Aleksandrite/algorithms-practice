#include <stdio.h>

/*
    Б3 Написать функцию, которая принимает радиус круга и отрисовывает его.
*/


void drawCircle(int radius) {
    if (radius <= 0) {
        return;
    }

    radius--;

    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {

            if (x * x + y * y <= radius * radius) {
                printf("0");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main(void) {

    int radius;
    printf("Enter radio: ");
    scanf("%d", &radius);

    drawCircle(radius);
}
