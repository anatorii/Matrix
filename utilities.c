#include "utilities.h"

#include <stdio.h>
#include <string.h>

#include "s21_matrix.h"

void print_matrix(matrix_t* m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->columns; j++) {
            if (j > 0) printf(" ");
            printf("% 10f", m->matrix[i][j]);
        }
        printf("\n");
    }
}
