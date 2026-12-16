#include <stdio.h>

/*
    Ч3 Дана квадратная матрица чисел в виде двумерного массива. 
    Определить является ли данный массив чисел симметричным относительно главной диагонали.
*/

const int SIZE = 3;

bool isSymmetricMatrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = i + 1; j < SIZE; j++) {
            if (matrix[i][j] != matrix[j][i])
                return false;
        }
    }
    return true;
}

int main(void) {

    int matrix[SIZE][SIZE] = {
        {1, 2, 3},
        {2, 4, 5},
        {3, 5, 6}
    };

    if (isSymmetricMatrix(matrix)) {
        printf("Matrix is symmetric");
    } else {
        printf("Matrix isn`t symmetric");
    }
}