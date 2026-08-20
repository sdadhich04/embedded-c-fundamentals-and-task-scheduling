//claude : 356

#include <stdio.h>
#include "hwlib.h"

// TODO: Implement void zero_2d(int* data, int rows, int cols)
void zero_2d(int* data, int rows, int cols) {
    for (int i = 0; i < rows * cols; i++) {
        *(data + i) = 0;
    }
}

void run_array_2d() {
    // TODO: Declare and print matrix[2][3] using different methods
    int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int rows = 2;
    int cols = 3;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // Both of these are equivalent:
            // Standard:  matrix[i][j]
            // Pointer:   *(&matrix[0][0] + i * cols + j)
            printf("matrix[%d][%d] = %d at %p\n",
                i, j,
                *(&matrix[0][0] + i * cols + j),
                (void*)(&matrix[0][0] + i * cols + j));
        }
    }


    // TODO: Call zero_2d and reprint
    zero_2d((int*)matrix, rows, cols);

    printf("Zeroed matrix:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}
