#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_mult_1) {
    matrix_t mat1 = {0};
    matrix_t mat2 = {0};
    matrix_t exp = {0};

    s21_create_matrix(3, 3, &mat1);
    mat1.matrix[0][0] = 1;
    mat1.matrix[1][0] = 10;
    mat1.matrix[0][2] = 2;

    s21_create_matrix(3, 3, &mat2);
    mat2.matrix[0][0] = 1;
    mat2.matrix[1][0] = 10;
    mat2.matrix[0][2] = 2;

    s21_create_matrix(3, 3, &exp);
    exp.matrix[0][0] = 1;
    exp.matrix[1][0] = 10;
    exp.matrix[0][2] = 2;
    exp.matrix[1][2] = 20;

    matrix_t act = {0};
    s21_mult_matrix(&mat1, &mat2, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_mult_2) {
    matrix_t mat1 = {0};
    matrix_t mat2 = {0};
    s21_create_matrix(0, 0, &mat1);
    s21_create_matrix(0, 0, &mat2);

    matrix_t act = {0};
    ck_assert_int_eq(s21_mult_matrix(&mat1, &mat2, &act), WR_MATRIX_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_mult_3) {
    matrix_t mat1 = {0};
    matrix_t mat2 = {0};
    s21_create_matrix(2, 3, &mat1);
    s21_create_matrix(5, 7, &mat2);

    matrix_t act = {0};
    ck_assert_int_eq(s21_mult_matrix(&mat1, &mat2, &act), CALC_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(err1) {
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(1, 1, &mat1);
    s21_create_matrix(1, 1, &mat2);
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_mult_matrix(&mat1, &mat2, NULL));
    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(err2) {
    matrix_t mat1;
    matrix_t result;
    s21_create_matrix(1, 1, &mat1);

    ck_assert_int_eq(WR_MATRIX_ERROR, s21_mult_matrix(&mat1, NULL, &result));
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(err3) {
    matrix_t mat1;
    matrix_t result;
    s21_create_matrix(1, 1, &mat1);

    ck_assert_int_eq(WR_MATRIX_ERROR, s21_mult_matrix(NULL, &mat1, &result));
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(err4) {
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_mult_matrix(NULL, NULL, NULL));
}
END_TEST

START_TEST(err5) {
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        s21_remove_matrix(&mat1);
        if (!s21_create_matrix(3, 3, &mat2)) {
            ck_assert_int_eq(WR_MATRIX_ERROR,
                             s21_mult_matrix(&mat1, &mat2, &result));
            s21_remove_matrix(&mat2);
        }
    }
}
END_TEST

START_TEST(err6) {
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        s21_remove_matrix(&mat1);
        if (!s21_create_matrix(3, 3, &mat2)) {
            ck_assert_int_eq(WR_MATRIX_ERROR,
                             s21_mult_matrix(&mat2, &mat1, &result));
            s21_remove_matrix(&mat2);
        }
    }
}
END_TEST

START_TEST(err7) {  // 3x4 and 3x5
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    if (!s21_create_matrix(3, 4, &mat1)) {
        if (!s21_create_matrix(3, 5, &mat2)) {
            ck_assert_int_eq(CALC_ERROR,
                             s21_mult_matrix(&mat2, &mat1, &result));
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(err8) {  // 3x3 and 7x3
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        if (!s21_create_matrix(7, 3, &mat2)) {
            ck_assert_int_eq(CALC_ERROR,
                             s21_mult_matrix(&mat1, &mat2, &result));
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t1) {
    /**
     *  -3  -6   -9     -1  -2  -3    18  36   54
     *   6   12   18  x  2   4   6 = -36 -72  -108
     *  -9  -18  -27    -3  -6  -9    54  108  162
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        if (!s21_create_matrix(rows, columbs, &mat2)) {
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < columbs; j++) {
                    mat1.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1) * 3;
                    mat2.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
                }
            }
            // assert
            error = s21_mult_matrix(&mat1, &mat2, &result);
            ck_assert_int_eq(OK, error);
            ck_assert_double_eq(result.matrix[0][0], 18);
            ck_assert_double_eq(result.matrix[0][1], 36);
            ck_assert_double_eq(result.matrix[0][2], 54);
            ck_assert_double_eq(result.matrix[1][0], -36);
            ck_assert_double_eq(result.matrix[1][1], -72);
            ck_assert_double_eq(result.matrix[1][2], -108);
            ck_assert_double_eq(result.matrix[2][0], 54);
            ck_assert_double_eq(result.matrix[2][1], 108);
            ck_assert_double_eq(result.matrix[2][2], 162);

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t2) {
    /**
     *  -1   2      -1  -2  -3    5  10  15
     *   2   4  x    2   4   6  = 6  12  18
     *  -3   6                    15 30  45
     *   4   8                    12 24  36
     */
    // arrange
    int rows1 = 4;
    int columbs1 = 2;
    int rows2 = 2;
    int columbs2 = 3;
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows1, columbs1, &mat1)) {
        if (!s21_create_matrix(rows2, columbs2, &mat2)) {
            for (int i = 0; i < rows1; i++) {
                for (int j = 0; j < columbs1; j++) {
                    mat1.matrix[i][j] =
                        pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
                }
            }
            for (int i = 0; i < rows2; i++) {
                for (int j = 0; j < columbs2; j++) {
                    mat2.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
                }
            }
            // assert
            error = s21_mult_matrix(&mat1, &mat2, &result);
            ck_assert_int_eq(OK, error);
            ck_assert_double_eq(result.matrix[0][0], 5);
            ck_assert_double_eq(result.matrix[0][1], 10);
            ck_assert_double_eq(result.matrix[0][2], 15);
            ck_assert_double_eq(result.matrix[1][0], 6);
            ck_assert_double_eq(result.matrix[1][1], 12);
            ck_assert_double_eq(result.matrix[1][2], 18);
            ck_assert_double_eq(result.matrix[2][0], 15);
            ck_assert_double_eq(result.matrix[2][1], 30);
            ck_assert_double_eq(result.matrix[2][2], 45);
            ck_assert_double_eq(result.matrix[3][0], 12);
            ck_assert_double_eq(result.matrix[3][1], 24);
            ck_assert_double_eq(result.matrix[3][2], 36);

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t3) {
    int rows1 = 7;
    int columbs1 = 4;
    int rows2 = 4;
    int columbs2 = 3;
    matrix_t mat1;
    matrix_t mat2;
    matrix_t res;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows1, columbs1, &mat1)) {
        if (!s21_create_matrix(rows2, columbs2, &mat2)) {
            if (!s21_create_matrix(rows1, columbs2, &res)) {
                for (int i = 0; i < rows1; i++) {
                    for (int j = 0; j < columbs1; j++) {
                        mat1.matrix[i][j] =
                            pow(-1, (i + 1) * (j + 1)) /
                            pow((i + 1) * (j + 1), (i + 1) * (j + 1));
                    }
                }
                for (int i = 0; i < rows2; i++) {
                    for (int j = 0; j < columbs2; j++) {
                        mat2.matrix[i][j] =
                            pow(-1, (i + 1) * (j + 1)) /
                            pow((i + 1) * (j + 1), (i + 1) * (j + 1) * 2);
                    }
                }
                for (int i = 0; i < rows1; i++) {
                    for (int j = 0; j < columbs2; j++) {
                        res.matrix[i][j] = 0;
                        for (int k = 0; k < columbs1; k++) {
                            res.matrix[i][j] +=
                                mat1.matrix[i][k] * mat2.matrix[k][j];
                        }
                    }
                }
                // assert
                error = s21_mult_matrix(&mat1, &mat2, &result);
                ck_assert_int_eq(OK, error);
                for (int i = 0; i < rows2; i++) {
                    for (int j = 0; j < columbs1; j++) {
                        ck_assert_double_eq(result.matrix[i][j],
                                            res.matrix[i][j]);
                    }
                }

                if (!error) s21_remove_matrix(&result);
                s21_remove_matrix(&res);
            }
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t4) {
    int rows1 = 2;
    int columbs1 = 5;
    int rows2 = 5;
    int columbs2 = 2;
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows1, columbs1, &mat1)) {
        if (!s21_create_matrix(rows2, columbs2, &mat2)) {
            mat1.matrix[0][0] = -0.1234578;
            mat1.matrix[0][1] = 846.3946115468;
            mat1.matrix[0][2] = 5.1124868;
            mat1.matrix[0][3] = 81.4621;
            mat1.matrix[0][4] = -0.000001234578;
            mat1.matrix[1][0] = 0.984631151;
            mat1.matrix[1][1] = 1234567946;
            mat1.matrix[1][2] = 999999.132456;
            mat1.matrix[1][3] = -7135.11111111;
            mat1.matrix[1][4] = 911111.64331;

            mat2.matrix[0][0] = 94654.1231468;
            mat2.matrix[0][1] = 881.7777;
            mat2.matrix[1][0] = -124868;
            mat2.matrix[1][1] = -3481.4621;
            mat2.matrix[2][0] = 500;
            mat2.matrix[2][1] = 1.000000001;
            mat2.matrix[3][0] = -7946;
            mat2.matrix[3][1] = -2456546;
            mat2.matrix[4][0] = -7135.11111111;
            mat2.matrix[4][1] = 1011.64331;

            // assert
            error = s21_mult_matrix(&mat1, &mat2, &result);
            ck_assert_int_eq(OK, error);

            ck_assert_double_eq_tol(result.matrix[0][0],
                                    -106344029.7388216041997, ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][1],
                                    -203062190.4194414850981, ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][0], -154163974375579.15624,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][1],
                                    -4279651064348.3173828125, ACCURACY_EQ);

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(s21_mult_matrix_0) {
    // failure with CALC_ERROR
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = DBL_MAX;
    s21_create_matrix(1, 1, &B);
    B.matrix[0][0] = DBL_MAX;
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_matrix_00) {
    // failure with CALC_ERROR
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    s21_create_matrix(2, 2, &A);
    A.matrix[0][0] = DBL_MAX;
    A.matrix[0][1] = DBL_MAX;
    A.matrix[1][0] = DBL_MAX;
    A.matrix[1][1] = DBL_MAX;
    s21_create_matrix(2, 2, &B);
    B.matrix[0][0] = DBL_MAX;
    B.matrix[0][1] = DBL_MAX;
    B.matrix[1][0] = DBL_MAX;
    B.matrix[1][1] = DBL_MAX;
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_matrix_3) {
    // failure with different dimensions of matrices
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    s21_create_matrix(3, 2, &A);
    s21_create_matrix(3, 2, &B);
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_mult_matrix_4) {
    // success with uninitialized values
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &B);
    s21_create_matrix(3, 3, &eq_matrix);
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_mult_matrix_6) {
    // success with task reference values
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(3, 2, &A);
    A.matrix[0][0] = 1, A.matrix[0][1] = 4;
    A.matrix[1][0] = 2, A.matrix[1][1] = 5;
    A.matrix[2][0] = 3, A.matrix[2][1] = 6;
    s21_create_matrix(2, 3, &B);
    B.matrix[0][0] = 1, B.matrix[0][1] = -1, B.matrix[0][2] = 1;
    B.matrix[1][0] = 2, B.matrix[1][1] = 3, B.matrix[1][2] = 4;
    s21_create_matrix(3, 3, &eq_matrix);
    eq_matrix.matrix[0][0] = 9, eq_matrix.matrix[0][1] = 11,
    eq_matrix.matrix[0][2] = 17;
    eq_matrix.matrix[1][0] = 12, eq_matrix.matrix[1][1] = 13,
    eq_matrix.matrix[1][2] = 22;
    eq_matrix.matrix[2][0] = 15, eq_matrix.matrix[2][1] = 15,
    eq_matrix.matrix[2][2] = 27;
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_mult_matrix_06) {
    int res = 0;
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t Z = {0};

    res = s21_mult_matrix(&A, &B, &Z);

    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&Z);

    ck_assert_int_eq(res, WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_mult_matrix_null_pointer) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    A.matrix[0][0] = 1;
    A.matrix[0][1] = 2;
    A.matrix[0][2] = 3;
    A.matrix[1][0] = 4;
    A.matrix[1][1] = 5;
    A.matrix[1][2] = 6;
    A.matrix[2][0] = 7;
    A.matrix[2][1] = 8;
    A.matrix[2][2] = 9;

    matrix_t result;
    ck_assert_int_eq(s21_mult_matrix(NULL, &A, &result), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_mult_matrix_null_pointer_res) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    A.matrix[0][0] = 1;
    A.matrix[0][1] = 2;
    A.matrix[0][2] = 3;
    A.matrix[1][0] = 4;
    A.matrix[1][1] = 5;
    A.matrix[1][2] = 6;
    A.matrix[2][0] = 7;
    A.matrix[2][1] = 8;
    A.matrix[2][2] = 9;
    matrix_t B;
    s21_create_matrix(3, 3, &B);
    B.matrix[0][0] = 1;
    B.matrix[0][1] = 2;
    B.matrix[0][2] = 3;
    B.matrix[1][0] = 4;
    B.matrix[1][1] = 5;
    B.matrix[1][2] = 6;
    B.matrix[2][0] = 7;
    B.matrix[2][1] = 8;
    B.matrix[2][2] = 9;
    ck_assert_int_eq(s21_mult_matrix(&A, &B, NULL), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_mult_matrix_null_pointer_rows) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.rows = 2;
    A.columns = 3;
    A.matrix = (double **)malloc(2 * sizeof(double *));
    A.matrix[0] = NULL;
    A.matrix[1] = NULL;
    matrix_t B;
    s21_create_matrix(3, 1, &B);
    matrix_t result;
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), WR_MATRIX_ERROR);
    s21_remove_matrix(&B);
    free(A.matrix);
}
END_TEST

START_TEST(s21_mult_matrix_null_pointer_rows2) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.rows = 2;
    A.columns = 3;
    A.matrix = (double **)malloc(2 * sizeof(double *));
    A.matrix[0] = NULL;
    A.matrix[1] = NULL;
    matrix_t B;
    s21_create_matrix(3, 2, &B);
    matrix_t result;
    ck_assert_int_eq(s21_mult_matrix(&B, &A, &result), WR_MATRIX_ERROR);
    s21_remove_matrix(&B);
    free(A.matrix);
}
END_TEST

START_TEST(s21_mult_matrix_normal) {
    // OK
    matrix_t A;
    s21_create_matrix(2, 3, &A);
    matrix_t B;
    s21_create_matrix(3, 1, &B);
    matrix_t result;
    matrix_t check;
    s21_create_matrix(2, 1, &check);
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_matrix_normal2) {
    // CALC_ERROR
    matrix_t A;
    s21_create_matrix(2, 3, &A);
    matrix_t B;
    s21_create_matrix(2, 1, &B);
    matrix_t result;
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_mult_matrix_normal3) {
    // OK
    matrix_t A;
    s21_create_matrix(2, 3, &A);
    matrix_t B;
    s21_create_matrix(3, 1, &B);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
        }
    }
    for (int i = 0; i < B.rows; ++i) {
        for (int j = 0; j < B.columns; ++j) {
            B.matrix[i][j] = i + j + 2;
        }
    }
    matrix_t check;
    s21_create_matrix(2, 1, &check);
    check.matrix[0][0] = 29;
    check.matrix[1][0] = 38;
    matrix_t result;
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_matrix_normal4) {
    // OK
    matrix_t A;
    s21_create_matrix(5, 10, &A);
    matrix_t B;
    s21_create_matrix(10, 2, &B);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
        }
    }
    for (int i = 0; i < B.rows; ++i) {
        for (int j = 0; j < B.columns; ++j) {
            B.matrix[i][j] = i + j + 2;
        }
    }
    matrix_t check;
    s21_create_matrix(5, 2, &check);
    check.matrix[0][0] = 505;
    check.matrix[0][1] = 570;
    check.matrix[1][0] = 570;
    check.matrix[1][1] = 645;
    check.matrix[2][0] = 635;
    check.matrix[2][1] = 720;
    check.matrix[3][0] = 700;
    check.matrix[3][1] = 795;
    check.matrix[4][0] = 765;
    check.matrix[4][1] = 870;
    matrix_t result;
    ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

// START_TEST(s21_mult_matrix_inf) {
//     // OK
//     matrix_t A;
//     s21_create_matrix(3, 3, &A);
//     matrix_t B;
//     s21_create_matrix(3, 3, &B);
//     matrix_t check;
//     s21_create_matrix(3, 3, &check);
//     for (int i = 0; i < A.rows; ++i) {
//         for (int j = 0; j < A.columns; ++j) {
//             A.matrix[i][j] = i + j + 2;
//             B.matrix[i][j] = i + j + 2;
//         }
//     }
//     B.matrix[2][0] = INFINITY;

//     // check.matrix[0][0] = INFINITY;
//     // check.matrix[0][1] = 38;
//     // check.matrix[0][2] = 47;
//     // check.matrix[1][0] = INFINITY;
//     // check.matrix[1][1] = 50;
//     // check.matrix[1][2] = 62;
//     // check.matrix[2][0] = INFINITY;
//     // check.matrix[2][1] = 62;
//     // check.matrix[2][2] = 77;

//     matrix_t result;
//     int result_status = s21_mult_matrix(&A, &B, &result);
//     ck_assert_int_eq(result_status, WR_MATRIX_ERROR);
//     s21_remove_matrix(&A);
//     s21_remove_matrix(&B);
//     s21_remove_matrix(&result);
//     // s21_remove_matrix(&check);
// }
// END_TEST

// START_TEST(s21_mult_matrix_inf_neg) {
//     // OK
//     matrix_t A;
//     s21_create_matrix(3, 3, &A);
//     matrix_t B;
//     s21_create_matrix(3, 3, &B);
//     for (int i = 0; i < A.rows; ++i) {
//         for (int j = 0; j < A.columns; ++j) {
//             A.matrix[i][j] = i + j + 2;
//             B.matrix[i][j] = i + j + 2;
//         }
//     }
//     B.matrix[2][0] = -INFINITY;
//     matrix_t result;
//     ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), WR_MATRIX_ERROR);
//     s21_remove_matrix(&A);
//     s21_remove_matrix(&B);
//     s21_remove_matrix(&result);
// }
// END_TEST

Suite *mult_suite(void) {
    Suite *s = suite_create("mult_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_mult_1);
    tcase_add_test(tc_core, test_mult_2);
    tcase_add_test(tc_core, test_mult_3);

    tcase_add_test(tc_core, err1);
    tcase_add_test(tc_core, err2);
    tcase_add_test(tc_core, err3);
    tcase_add_test(tc_core, err4);
    tcase_add_test(tc_core, err5);
    tcase_add_test(tc_core, err6);
    tcase_add_test(tc_core, err7);
    tcase_add_test(tc_core, err8);
    tcase_add_test(tc_core, t1);
    tcase_add_test(tc_core, t2);
    tcase_add_test(tc_core, t3);
    tcase_add_test(tc_core, t4);

    tcase_add_test(tc_core, s21_mult_matrix_0);
    tcase_add_test(tc_core, s21_mult_matrix_00);
    tcase_add_test(tc_core, s21_mult_matrix_3);
    tcase_add_test(tc_core, s21_mult_matrix_4);
    tcase_add_test(tc_core, s21_mult_matrix_6);
    tcase_add_test(tc_core, s21_mult_matrix_06);

    tcase_add_test(tc_core, s21_mult_matrix_normal4);
    tcase_add_test(tc_core, s21_mult_matrix_normal3);
    tcase_add_test(tc_core, s21_mult_matrix_normal2);
    tcase_add_test(tc_core, s21_mult_matrix_normal);
    // tcase_add_test(tc_core, s21_mult_matrix_inf);
    // tcase_add_test(tc_core, s21_mult_matrix_inf_neg);
    tcase_add_test(tc_core, s21_mult_matrix_null_pointer_rows2);
    tcase_add_test(tc_core, s21_mult_matrix_null_pointer_rows);
    tcase_add_test(tc_core, s21_mult_matrix_null_pointer_res);
    tcase_add_test(tc_core, s21_mult_matrix_null_pointer);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_mult_matrix(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = mult_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
