#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_transpose_1) {
    matrix_t mat1 = {0};
    s21_create_matrix(3, 2, &mat1);
    mat1.matrix[0][0] = 1;
    mat1.matrix[1][0] = 10;

    matrix_t exp = {0};
    s21_create_matrix(2, 3, &exp);
    exp.matrix[0][0] = 1;
    exp.matrix[0][1] = 10;

    matrix_t act = {0};
    s21_transpose(&mat1, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_transpose_2) {
    matrix_t mat1 = {0};
    s21_create_matrix(0, 0, &mat1);

    matrix_t act = {0};
    ck_assert_int_eq(s21_transpose(&mat1, &act), WR_MATRIX_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(err1) {
    matrix_t mat1;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_transpose(&mat1, NULL));
}
END_TEST

START_TEST(err3) {
    matrix_t result;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_transpose(NULL, &result));
}
END_TEST

START_TEST(err5) {
    matrix_t mat1;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        s21_remove_matrix(&mat1);
        ck_assert_int_eq(WR_MATRIX_ERROR, s21_transpose(&mat1, &result));
    }
}
END_TEST

START_TEST(t1) {
    /**
     *  -1  -2  -3       -1  2  -3
     *   2   4   6 ^T  = -2  4  -6
     *  -3  -6  -9       -3  6  -9
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columbs; j++) {
                mat1.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
            }
        }
        // assert
        error = s21_transpose(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result.matrix[0][0], -1);
        ck_assert_double_eq(result.matrix[0][1], 2);
        ck_assert_double_eq(result.matrix[0][2], -3);
        ck_assert_double_eq(result.matrix[1][0], -2);
        ck_assert_double_eq(result.matrix[1][1], 4);
        ck_assert_double_eq(result.matrix[1][2], -6);
        ck_assert_double_eq(result.matrix[2][0], -3);
        ck_assert_double_eq(result.matrix[2][1], 6);
        ck_assert_double_eq(result.matrix[2][2], -9);

        if (!error) s21_remove_matrix(&result);

        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t2) {
    /**
     *  -1   2  -3       -1  2 -3  4
     *   2   4   6  ^T =  2  4  6  8
     *  -3   6  -9       -3  6 -9  12
     *   4   8   12
     */
    // arrange
    int rows = 4;
    int columbs = 3;
    matrix_t mat1;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columbs; j++) {
                mat1.matrix[i][j] =
                    pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
            }
        }
        // assert
        error = s21_transpose(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result.matrix[0][0], -1);
        ck_assert_double_eq(result.matrix[0][1], 2);
        ck_assert_double_eq(result.matrix[0][2], -3);
        ck_assert_double_eq(result.matrix[0][3], 4);
        ck_assert_double_eq(result.matrix[1][0], 2);
        ck_assert_double_eq(result.matrix[1][1], 4);
        ck_assert_double_eq(result.matrix[1][2], 6);
        ck_assert_double_eq(result.matrix[1][3], 8);
        ck_assert_double_eq(result.matrix[2][0], -3);
        ck_assert_double_eq(result.matrix[2][1], 6);
        ck_assert_double_eq(result.matrix[2][2], -9);
        ck_assert_double_eq(result.matrix[2][3], 12);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t3) {
    int rows = 7;
    int columbs = 4;
    matrix_t mat1;
    matrix_t res;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        if (!s21_create_matrix(columbs, rows, &res)) {
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < columbs; j++) {
                    mat1.matrix[i][j] =
                        pow(-1, (i + 1) * (j + 1)) /
                        pow((i + 1) * (j + 1), (i + 1) * (j + 1));
                    res.matrix[j][i] =
                        pow(-1, (i + 1) * (j + 1)) /
                        pow((i + 1) * (j + 1), (i + 1) * (j + 1));
                }
            }
            // assert
            error = s21_transpose(&mat1, &result);
            ck_assert_int_eq(OK, error);
            for (int i = 0; i < columbs; i++) {
                for (int j = 0; j < rows; j++) {
                    ck_assert_double_eq(result.matrix[i][j], res.matrix[i][j]);
                }
            }

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&res);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t4) {
    int rows = 2;
    int columbs = 5;
    matrix_t mat1;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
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
        // assert
        error = s21_transpose(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq_tol(result.matrix[0][0], -0.1234578, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][1], 0.984631151, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][0], 846.3946115468,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][1], 1234567946, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][0], 5.1124868, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][1], 999999.132456,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[3][0], 81.4621, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[3][1], -7135.11111111,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[4][0], -0.000001234578,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[4][1], 911111.64331, ACCURACY_EQ);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(s21_transpose_5) {
    // success with task reference values and 3x2 matrix
    matrix_t A = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(3, 2, &A);
    s21_create_matrix(2, 3, &eq_matrix);
    A.matrix[0][0] = 1, A.matrix[0][1] = 4;
    A.matrix[1][0] = 2, A.matrix[1][1] = 5;
    A.matrix[2][0] = 3, A.matrix[2][1] = 6;
    ck_assert_int_eq(s21_transpose(&A, &result), OK);
    eq_matrix.matrix[0][0] = 1, eq_matrix.matrix[0][1] = 2,
    eq_matrix.matrix[0][2] = 3;
    eq_matrix.matrix[1][0] = 4, eq_matrix.matrix[1][1] = 5,
    eq_matrix.matrix[1][2] = 6;
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    ck_assert_int_eq(result.rows, 2);
    ck_assert_int_eq(result.columns, 3);
    s21_remove_matrix(&A);
    s21_remove_matrix(&eq_matrix);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_transpose_null_pointer) {
    // WR_MATRIX_ERROR
    matrix_t result;
    ck_assert_int_eq(s21_transpose(NULL, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_transpose_null_pointer_res) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 2, &A);
    ck_assert_int_eq(s21_transpose(&A, NULL), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_transpose_null_pointer_matrix) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.matrix = NULL;
    matrix_t result;
    ck_assert_int_eq(s21_transpose(&A, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_transpose_null_pointer_rows) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.rows = 3;
    A.columns = 3;
    A.matrix = (double **)malloc(3 * sizeof(double *));
    A.matrix[0] = NULL;
    A.matrix[1] = NULL;
    A.matrix[2] = NULL;
    matrix_t result;
    ck_assert_int_eq(s21_transpose(&A, &result), WR_MATRIX_ERROR);
    free(A.matrix);
}
END_TEST

START_TEST(s21_transpose_normal) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t result;
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    ck_assert_int_eq(s21_transpose(&A, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_transpose_normal2) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
        }
    }
    check.matrix[0][0] = 2;
    check.matrix[0][1] = 3;
    check.matrix[0][2] = 4;
    check.matrix[1][0] = 3;
    check.matrix[1][1] = 4;
    check.matrix[1][2] = 5;
    check.matrix[2][0] = 4;
    check.matrix[2][1] = 5;
    check.matrix[2][2] = 6;
    matrix_t result;
    ck_assert_int_eq(s21_transpose(&A, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_transpose_normal3) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 4, &A);
    matrix_t check;
    s21_create_matrix(4, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
            check.matrix[j][i] = i + j + 2;
        }
    }
    matrix_t result;
    ck_assert_int_eq(s21_transpose(&A, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

// START_TEST(s21_transpose_inf) {
//     // OK
//     matrix_t A;
//     s21_create_matrix(3, 3, &A);
//     for (int i = 0; i < A.rows; ++i) {
//         for (int j = 0; j < A.columns; ++j) {
//             A.matrix[i][j] = i + j + 2;
//         }
//     }
//     A.matrix[2][0] = INFINITY;
//     matrix_t result;
//     ck_assert_int_eq(s21_transpose(&A, &result), WR_MATRIX_ERROR);
//     s21_remove_matrix(&A);
//     s21_remove_matrix(&result);
// }
// END_TEST

// START_TEST(s21_transpose_inf_neg) {
//     // OK
//     matrix_t A;
//     s21_create_matrix(3, 3, &A);
//     for (int i = 0; i < A.rows; ++i) {
//         for (int j = 0; j < A.columns; ++j) {
//             A.matrix[i][j] = i + j + 2;
//         }
//     }
//     A.matrix[2][0] = -INFINITY;
//     matrix_t result;
//     ck_assert_int_eq(s21_transpose(&A, &result), WR_MATRIX_ERROR);
//     s21_remove_matrix(&A);
//     s21_remove_matrix(&result);
// }
// END_TEST

Suite *transpose_suite(void) {
    Suite *s = suite_create("transpose_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_transpose_1);
    tcase_add_test(tc_core, test_transpose_2);

    tcase_add_test(tc_core, err1);
    tcase_add_test(tc_core, err3);
    tcase_add_test(tc_core, err5);

    tcase_add_test(tc_core, t1);
    tcase_add_test(tc_core, t2);
    tcase_add_test(tc_core, t3);
    tcase_add_test(tc_core, t4);

    tcase_add_test(tc_core, s21_transpose_5);
    tcase_add_test(tc_core, s21_transpose_normal);
    tcase_add_test(tc_core, s21_transpose_normal2);
    tcase_add_test(tc_core, s21_transpose_normal3);
    tcase_add_test(tc_core, s21_transpose_null_pointer);
    tcase_add_test(tc_core, s21_transpose_null_pointer_res);
    tcase_add_test(tc_core, s21_transpose_null_pointer_matrix);
    tcase_add_test(tc_core, s21_transpose_null_pointer_rows);
    // tcase_add_test(tc_core, s21_transpose_inf);
    // tcase_add_test(tc_core, s21_transpose_inf_neg);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_transpose(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = transpose_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
