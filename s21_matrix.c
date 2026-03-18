#include "s21_matrix.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utilities.h"

void sub_matrix(matrix_t* src, matrix_t* dst, int r, int c) {
    int di = 0;
    for (int i = 0; i < src->rows; i++) {
        if (i == r) continue;
        int dj = 0;
        for (int j = 0; j < src->columns; j++) {
            if (j == c) continue;
            dst->matrix[di][dj] = src->matrix[i][j];
            dj++;
        }
        di++;
    }
}

double determinant(matrix_t* m) {
    double det = 0;
    if (m->rows == 1) {
        det = m->matrix[0][0];
    } else if (m->rows == 2) {
        det = m->matrix[0][0] * m->matrix[1][1] -
              m->matrix[0][1] * m->matrix[1][0];
    } else {
        matrix_variable(matrix);
        s21_create_matrix(m->rows - 1, m->rows - 1, &matrix);
        for (int j = 0; j < m->columns; j++) {
            sub_matrix(m, &matrix, 0, j);
            det +=
                (j % 2 == 0 ? 1 : -1) * m->matrix[0][j] * determinant(&matrix);
        }
        remove_matrix(matrix);
    }
    return det;
}

int s21_create_matrix(int rows, int columns, matrix_t* result) {
    int result_status = OK;
    if (result == NULL || rows < 1 || columns < 1) {
        result_status = WR_MATRIX_ERROR;
    } else {
        double** buffer =
            malloc(sizeof(double*) * rows + sizeof(double) * rows * columns);
        if (!buffer) {
            result_status = WR_MATRIX_ERROR;
        } else {
            result->rows = rows;
            result->columns = columns;
            result->matrix = buffer;
            double* matrix = (double*)(buffer + rows);
            for (int i = 0; i < rows; i++) {
                buffer[i] = matrix + columns * i;
            }
            for (int i = 0; i < result->rows; i++) {
                for (int j = 0; j < result->columns; j++) {
                    result->matrix[i][j] = 0;
                }
            }
        }
    }
    return result_status;
}

void s21_remove_matrix(matrix_t* A) {
    if (A != NULL && A->matrix != NULL) {
        free(A->matrix);
        A->matrix = NULL;
        A->rows = 0;
        A->columns = 0;
    }
}

int s21_eq_matrix(matrix_t* A, matrix_t* B) {
    int result_status = SUCCESS;
    if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL ||
        A->rows != B->rows || A->columns != B->columns) {
        result_status = FAILURE;
    }
    if (result_status == SUCCESS) {
        for (int i = 0; i < A->rows; i++) {
            for (int j = 0; j < A->columns; j++) {
                double sub = fabsl(A->matrix[i][j] - B->matrix[i][j]);
                if (sub >= ACCURACY_EQ) {
                    result_status = FAILURE;
                    break;
                }
            }
            if (result_status == FAILURE) break;
        }
    }
    return result_status;
}

int s21_sum_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
    int result_status = OK;

    if (!result_status && (A == NULL || B == NULL || result == NULL ||
                           A->matrix == NULL || B->matrix == NULL)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status &&
        (A->rows <= 0 || A->columns <= 0 || B->rows <= 0 || B->columns <= 0)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows != B->rows || A->columns != B->columns)) {
        result_status = CALC_ERROR;
    }

    if (!result_status) {
        for (int i = 0; i < A->rows; i++) {
            if (A->matrix[i] == NULL || B->matrix[i] == NULL) {
                result_status = WR_MATRIX_ERROR;
                break;
            }
        }
    }

    if (result_status == OK) {
        s21_create_matrix(A->rows, A->columns, result);
        for (int i = 0; i < A->rows; i++) {
            for (int j = 0; j < A->columns; j++) {
                if (A->matrix[i][j] == __DBL_MAX__ ||
                    B->matrix[i][j] == __DBL_MAX__) {
                    result_status = CALC_ERROR;
                    break;
                }
                result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
            }
            if (result_status) break;
        }
    }

    return result_status;
}

int s21_sub_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
    int result_status = OK;

    if (!result_status && (A == NULL || B == NULL || result == NULL ||
                           A->matrix == NULL || B->matrix == NULL)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status &&
        (A->rows <= 0 || A->columns <= 0 || B->rows <= 0 || B->columns <= 0)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows != B->rows || A->columns != B->columns)) {
        result_status = CALC_ERROR;
    }

    if (!result_status) {
        for (int i = 0; i < A->rows; i++) {
            if (A->matrix[i] == NULL || B->matrix[i] == NULL) {
                result_status = WR_MATRIX_ERROR;
                break;
            }
        }
    }

    if (result_status == OK) {
        s21_create_matrix(A->rows, A->columns, result);
        for (int i = 0; i < A->rows; i++) {
            for (int j = 0; j < A->columns; j++) {
                result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
            }
        }
    }

    return result_status;
}

int s21_mult_number(matrix_t* A, double number, matrix_t* result) {
    int result_status = OK;

    if (!result_status && (A == NULL || result == NULL || A->matrix == NULL)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows <= 0 || A->columns <= 0)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && number == INFINITY) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && number == __DBL_MAX__) {
        result_status = CALC_ERROR;
    }

    if (result_status == OK) {
        s21_create_matrix(A->rows, A->columns, result);
        for (int i = 0; i < A->rows; i++) {
            for (int j = 0; j < A->columns; j++) {
                if (A->matrix[i][j] == __DBL_MAX__) {
                    result_status = CALC_ERROR;
                    break;
                }
                result->matrix[i][j] = A->matrix[i][j] * number;
            }
            if (result_status) break;
        }
    }

    return result_status;
}

int s21_mult_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
    int result_status = OK;

    if (!result_status && (A == NULL || B == NULL || result == NULL ||
                           A->matrix == NULL || B->matrix == NULL)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status &&
        (A->rows <= 0 || A->columns <= 0 || B->rows <= 0 || B->columns <= 0)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && A->columns != B->rows) {
        result_status = CALC_ERROR;
    }

    if (!result_status) {
        for (int i = 0; i < A->rows; i++) {
            if (A->matrix[i] == NULL) {
                result_status = WR_MATRIX_ERROR;
                break;
            }
        }
        for (int i = 0; i < B->rows; i++) {
            if (B->matrix[i] == NULL) {
                result_status = WR_MATRIX_ERROR;
                break;
            }
        }
    }

    // if (!result_status) {
    //     int r = 0;
    //     for (int i = 0; i < A->rows; i++) {
    //         for (int j = 0; j < A->columns; j++) {
    //             if (isinf(A->matrix[i][j])) {
    //                 r = 1;
    //                 break;
    //             }
    //         }
    //     }
    //     for (int i = 0; i < B->rows; i++) {
    //         char str[20] = "";
    //         for (int j = 0; j < B->columns; j++) {
    //             sprintf(str, "%f", B->matrix[i][j]);
    //             if (strcmp(str, "inf") == 0) {
    //                 r = 1;
    //                 break;
    //             }
    //         }
    //     }
    //     result_status = r;
    // }

    if (result_status == OK) {
        s21_create_matrix(A->rows, B->columns, result);
        for (int i = 0; i < result->rows; i++) {
            for (int j = 0; j < result->columns; j++) {
                for (int k = 0; k < A->columns; k++) {
                    if (A->matrix[i][k] == __DBL_MAX__ ||
                        B->matrix[k][j] == __DBL_MAX__) {
                        result_status = CALC_ERROR;
                        break;
                    }
                    result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
                }
            }
        }
    }

    return result_status;
}

int s21_transpose(matrix_t* A, matrix_t* result) {
    int result_status = OK;

    if (!result_status && (A == NULL || result == NULL || A->matrix == NULL)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows <= 0 || A->columns <= 0)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status) {
        for (int i = 0; i < A->rows; i++) {
            if (A->matrix[i] == NULL) {
                result_status = WR_MATRIX_ERROR;
                break;
            }
        }
    }

    if (result_status == OK) {
        s21_create_matrix(A->columns, A->rows, result);
        for (int i = 0; i < A->rows; i++) {
            for (int j = 0; j < A->columns; j++) {
                result->matrix[j][i] = A->matrix[i][j];
            }
        }
    }

    return result_status;
}

int s21_calc_complements(matrix_t* A, matrix_t* result) {
    int result_status = OK;

    if (!result_status && (A == NULL || result == NULL || A->matrix == NULL)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows <= 0 || A->columns <= 0)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows != A->columns)) {
        result_status = CALC_ERROR;
    }

    if (result_status == OK) {
        s21_create_matrix(A->columns, A->rows, result);
        if (A->rows == 1) {
            result->matrix[0][0] = 1;
        } else {
            matrix_variable(matrix);
            s21_create_matrix(A->rows - 1, A->rows - 1, &matrix);
            for (int i = 0; i < A->rows; i++) {
                for (int j = 0; j < A->columns; j++) {
                    sub_matrix(A, &matrix, i, j);
                    result->matrix[i][j] =
                        determinant(&matrix) * ((i + j) % 2 == 0 ? 1 : -1);
                }
            }
            remove_matrix(matrix);
        }
    }

    return result_status;
}

int s21_determinant(matrix_t* A, double* result) {
    int result_status = OK;

    if (!result_status && (A == NULL || result == NULL || A->matrix == NULL)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows <= 0 || A->columns <= 0)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows != A->columns)) {
        result_status = CALC_ERROR;
    }

    if (!result_status) {
        for (int i = 0; i < A->rows; i++) {
            if (A->matrix[i] == NULL) {
                result_status = WR_MATRIX_ERROR;
                break;
            }
        }
    }

    if (result_status == OK) {
        *result = determinant(A);
    }

    return result_status;
}

int s21_inverse_matrix(matrix_t* A, matrix_t* result) {
    int result_status = OK;

    if (!result_status && (A == NULL || result == NULL || A->matrix == NULL)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows <= 0 || A->columns <= 0)) {
        result_status = WR_MATRIX_ERROR;
    }

    if (!result_status && (A->rows != A->columns)) {
        result_status = CALC_ERROR;
    }

    double det = 0;
    if (result_status == OK) {
        s21_determinant(A, &det);
        if (fabsl(det) <= ACCURACY_EQ) {
            result_status = CALC_ERROR;
        }
    }

    if (result_status == OK) {
        if (A->rows == 1) {
            s21_create_matrix(A->columns, A->rows, result);
            result->matrix[0][0] = 1.0 / A->matrix[0][0];
        } else {
            matrix_variable(complements);
            matrix_variable(transp);
            result_status = s21_calc_complements(A, &complements);
            if (result_status == OK) {
                result_status = s21_transpose(&complements, &transp);
            }
            if (result_status == OK) {
                result_status = s21_mult_number(&transp, 1 / det, result);
            }
            remove_matrix(complements);
            remove_matrix(transp);
        }
    }

    return result_status;
}
