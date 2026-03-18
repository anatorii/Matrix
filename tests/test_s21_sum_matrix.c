#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_sum_1) {
    matrix_t mat1 = {0};
    s21_create_matrix(1, 2, &mat1);
    mat1.matrix[0][0] = 1;
    mat1.matrix[0][1] = 2;

    matrix_t mat2 = {0};
    s21_create_matrix(1, 2, &mat2);
    mat2.matrix[0][0] = 2;
    mat2.matrix[0][1] = 5;

    matrix_t exp = {0};
    s21_create_matrix(1, 2, &exp);
    exp.matrix[0][0] = 3;
    exp.matrix[0][1] = 7;

    matrix_t act;
    s21_sum_matrix(&mat1, &mat2, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_sum_2) {
    matrix_t mat1 = {0};
    s21_create_matrix(0, 0, &mat1);

    matrix_t mat2 = {0};
    s21_create_matrix(0, 0, &mat2);

    matrix_t act = {0};
    ck_assert_int_eq(s21_sum_matrix(&mat1, &mat2, &act), WR_MATRIX_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_sum_3) {
    matrix_t mat1 = {0};
    s21_create_matrix(2, 3, &mat1);

    matrix_t mat2 = {0};
    s21_create_matrix(5, 7, &mat2);

    matrix_t act = {0};
    ck_assert_int_eq(s21_sum_matrix(&mat1, &mat2, &act), CALC_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(err1) {
    matrix_t mat1;
    matrix_t mat2;
    if (!s21_create_matrix(3, 3, &mat1)) {
        if (!s21_create_matrix(3, 3, &mat2)) {
            ck_assert_int_eq(WR_MATRIX_ERROR,
                             s21_sum_matrix(&mat1, &mat2, NULL));
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(err2) {
    matrix_t mat1;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        ck_assert_int_eq(WR_MATRIX_ERROR, s21_sum_matrix(&mat1, NULL, &result));
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(err3) {
    matrix_t mat1;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        ck_assert_int_eq(WR_MATRIX_ERROR, s21_sum_matrix(NULL, &mat1, &result));
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(err4) {
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_sum_matrix(NULL, NULL, NULL));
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
                             s21_sum_matrix(&mat1, &mat2, &result));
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
                             s21_sum_matrix(&mat2, &mat1, &result));
            s21_remove_matrix(&mat2);
        }
    }
}
END_TEST

START_TEST(err7) {  // 3x3 and 3x5
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        if (!s21_create_matrix(3, 5, &mat2)) {
            ck_assert_int_eq(CALC_ERROR, s21_sum_matrix(&mat2, &mat1, &result));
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
            ck_assert_int_eq(CALC_ERROR, s21_sum_matrix(&mat2, &mat1, &result));
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t1) {
    /**
     *  -1  -2  -3    -1  -2  -3    -2  -4  -6
     *   2   4   6  +  2   4   6 =   4   8   12
     *  -3  -6  -9    -3  -6  -9    -6  -12 -18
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
                    mat1.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
                    mat2.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
                }
            }
            // assert
            error = s21_sum_matrix(&mat2, &mat1, &result);
            ck_assert_int_eq(OK, error);
            ck_assert_double_eq(result.matrix[0][0], -2);
            ck_assert_double_eq(result.matrix[0][1], -4);
            ck_assert_double_eq(result.matrix[0][2], -6);
            ck_assert_double_eq(result.matrix[1][0], 4);
            ck_assert_double_eq(result.matrix[1][1], 8);
            ck_assert_double_eq(result.matrix[1][2], 12);
            ck_assert_double_eq(result.matrix[2][0], -6);
            ck_assert_double_eq(result.matrix[2][1], -12);
            ck_assert_double_eq(result.matrix[2][2], -18);

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t2) {
    /**
     *  -1   2  -3      -1  -2  -3    -2  0  -6
     *   2   4   6  +    2   4   6  =  4  8   12
     *  -3   6  -9      -3  -6  -9    -6  0  -18
     *   4   8   12      4   8   12    8  16  24
     */
    // arrange
    int rows = 4;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        if (!s21_create_matrix(rows, columbs, &mat2)) {
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < columbs; j++) {
                    mat1.matrix[i][j] =
                        pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
                    mat2.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
                }
            }
            // assert
            error = s21_sum_matrix(&mat2, &mat1, &result);
            ck_assert_int_eq(OK, error);
            ck_assert_double_eq(result.matrix[0][0], -2);
            ck_assert_double_eq(result.matrix[0][1], 0);
            ck_assert_double_eq(result.matrix[0][2], -6);
            ck_assert_double_eq(result.matrix[1][0], 4);
            ck_assert_double_eq(result.matrix[1][1], 8);
            ck_assert_double_eq(result.matrix[1][2], 12);
            ck_assert_double_eq(result.matrix[2][0], -6);
            ck_assert_double_eq(result.matrix[2][1], 0);
            ck_assert_double_eq(result.matrix[2][2], -18);
            ck_assert_double_eq(result.matrix[3][0], 8);
            ck_assert_double_eq(result.matrix[3][1], 16);
            ck_assert_double_eq(result.matrix[3][2], 24);

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t3) {
    int rows = 7;
    int columbs = 4;
    matrix_t mat1;
    matrix_t mat2;
    matrix_t res;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        if (!s21_create_matrix(rows, columbs, &mat2)) {
            if (!s21_create_matrix(rows, columbs, &res)) {
                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < columbs; j++) {
                        mat1.matrix[i][j] =
                            pow(-1, (i + 1) * (j + 1)) /
                            pow((i + 1) * (j + 1), (i + 1) * (j + 1));
                        mat2.matrix[i][j] =
                            pow(-1, (i + 1) * (j + 1)) /
                            pow((i + 1) * (j + 1), (i + 1) * (j + 1) * 2);
                        res.matrix[i][j] =
                            pow(-1, (i + 1) * (j + 1)) /
                                pow((i + 1) * (j + 1), (i + 1) * (j + 1)) +
                            pow(-1, (i + 1) * (j + 1)) /
                                pow((i + 1) * (j + 1), (i + 1) * (j + 1) * 2);
                    }
                }
                // assert
                error = s21_sum_matrix(&mat2, &mat1, &result);
                ck_assert_int_eq(OK, error);
                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < columbs; j++) {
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
    int rows = 2;
    int columbs = 5;
    matrix_t mat1;
    matrix_t mat2;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        if (!s21_create_matrix(rows, columbs, &mat2)) {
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
            mat2.matrix[0][2] = -124868;
            mat2.matrix[0][3] = -3481.4621;
            mat2.matrix[0][4] = 500;
            mat2.matrix[1][0] = 1.000000001;
            mat2.matrix[1][1] = -7946;
            mat2.matrix[1][2] = -2456546;
            mat2.matrix[1][3] = -7135.11111111;
            mat2.matrix[1][4] = 1011.64331;

            // assert
            error = s21_sum_matrix(&mat2, &mat1, &result);
            ck_assert_int_eq(OK, error);

            ck_assert_double_eq_tol(result.matrix[0][0], 94653.999689,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][1], 1728.1723115468,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][2], -124862.8875132,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][3], -3400, ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][4], 499.999998765422,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][0], 1.984631152,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][1], 1234560000,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][2], -1456546.867544,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][3], -14270.22222222,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][4], 912123.28662,
                                    ACCURACY_EQ);

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(s21_sum_matrix_0) {
    // failure with CALC_ERROR
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = DBL_MAX;
    s21_create_matrix(1, 1, &B);
    B.matrix[0][0] = DBL_MAX;
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_sum_matrix_00) {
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
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_sum_matrix_1) {
    // failure error with wrong matrices
    matrix_t A = {0};
    matrix_t B = {0};
    ck_assert_int_eq(s21_sum_matrix(&A, &B, NULL), WR_MATRIX_ERROR);
}

END_TEST

START_TEST(s21_sum_matrix_2) {
    // failure with different dimensions of matrices
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    s21_create_matrix(4, 4, &A);
    s21_create_matrix(5, 5, &B);
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_sum_matrix_5) {
    // sucess with uninitialized values
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(5, 5, &A);
    s21_create_matrix(5, 5, &B);
    s21_create_matrix(5, 5, &eq_matrix);
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_sum_matrix_6) {
    // sucess with task refence
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &B);
    s21_create_matrix(3, 3, &eq_matrix);
    A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
    A.matrix[1][0] = 0, A.matrix[1][1] = 4, A.matrix[1][2] = 5;
    A.matrix[2][0] = 0, A.matrix[2][1] = 0, A.matrix[2][2] = 6;
    B.matrix[0][0] = 1, B.matrix[0][1] = 0, B.matrix[0][2] = 0;
    B.matrix[1][0] = 2, B.matrix[1][1] = 0, B.matrix[1][2] = 0;
    B.matrix[2][0] = 3, B.matrix[2][1] = 4, B.matrix[2][2] = 1;
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), OK);
    eq_matrix.matrix[0][0] = 2, eq_matrix.matrix[0][1] = 2,
    eq_matrix.matrix[0][2] = 3;
    eq_matrix.matrix[1][0] = 2, eq_matrix.matrix[1][1] = 4,
    eq_matrix.matrix[1][2] = 5;
    eq_matrix.matrix[2][0] = 3, eq_matrix.matrix[2][1] = 4,
    eq_matrix.matrix[2][2] = 7;
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_sum_matrix_08) {
    int res = 0;
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t Z = {0};

    s21_create_matrix(4, 2, &A);

    s21_create_matrix(4, 3, &B);

    res = s21_sum_matrix(&A, &B, &Z);

    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&Z);

    ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST
START_TEST(s21_sum_null_pointer) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(2, 2, &A);
    matrix_t result;
    ck_assert_int_eq(s21_sum_matrix(&A, NULL, &result), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_sum_null_pointer_res) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(2, 2, &A);
    A.matrix[0][0] = 1;
    A.matrix[0][1] = 2;
    A.matrix[1][0] = 3;
    A.matrix[1][1] = 4;
    matrix_t B;
    s21_create_matrix(2, 2, &B);
    B.matrix[0][0] = 1;
    B.matrix[0][1] = 2;
    B.matrix[1][0] = 3;
    B.matrix[1][1] = 4;
    ck_assert_int_eq(s21_sum_matrix(&A, &B, NULL), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_sum_null_pointer_matrix) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.matrix = NULL;
    matrix_t B;
    s21_create_matrix(2, 2, &B);
    B.matrix[0][0] = 1;
    B.matrix[0][1] = 2;
    B.matrix[1][0] = 3;
    B.matrix[1][1] = 4;
    matrix_t result;
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), WR_MATRIX_ERROR);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_sum_null_pointer_rows) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.rows = 3;
    A.columns = 3;
    A.matrix = (double **)malloc(3 * sizeof(double *));
    A.matrix[0] = NULL;
    A.matrix[1] = NULL;
    A.matrix[2] = NULL;
    matrix_t B;
    matrix_t result;
    s21_create_matrix(3, 3, &B);
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), WR_MATRIX_ERROR);
    s21_remove_matrix(&B);
    free(A.matrix);
}
END_TEST

START_TEST(s21_sum_normal) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t B;
    s21_create_matrix(3, 3, &B);
    matrix_t result;
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_sum_normal2) {
    // CALC_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t B;
    s21_create_matrix(3, 4, &B);
    matrix_t result;
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_sum_normal3) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t B;
    s21_create_matrix(3, 3, &B);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
            B.matrix[i][j] = i + j + 2;
            check.matrix[i][j] = (i + j + 2) * 2;
        }
    }
    matrix_t result;
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_sum_normal4) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t B;
    s21_create_matrix(3, 3, &B);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
            B.matrix[i][j] = i + j + 2;
            check.matrix[i][j] = (i + j + 2) * 2;
        }
    }
    B.matrix[0][2] = -1;
    check.matrix[0][2] = 3;
    matrix_t result;
    ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

Suite *sum_suite(void) {
    Suite *s = suite_create("sum_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_sum_1);
    tcase_add_test(tc_core, test_sum_2);
    tcase_add_test(tc_core, test_sum_3);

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

    tcase_add_test(tc_core, s21_sum_matrix_00);

    tcase_add_test(tc_core, s21_sum_matrix_0);
    tcase_add_test(tc_core, s21_sum_matrix_1);
    tcase_add_test(tc_core, s21_sum_matrix_2);
    tcase_add_test(tc_core, s21_sum_matrix_5);
    tcase_add_test(tc_core, s21_sum_matrix_6);
    tcase_add_test(tc_core, s21_sum_matrix_08);
    tcase_add_test(tc_core, s21_sum_normal);
    tcase_add_test(tc_core, s21_sum_normal2);
    tcase_add_test(tc_core, s21_sum_normal3);
    tcase_add_test(tc_core, s21_sum_normal4);
    tcase_add_test(tc_core, s21_sum_null_pointer_rows);
    tcase_add_test(tc_core, s21_sum_null_pointer_matrix);
    tcase_add_test(tc_core, s21_sum_null_pointer_res);
    tcase_add_test(tc_core, s21_sum_null_pointer);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_sum_matrix(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = sum_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
