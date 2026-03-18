#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_eq_1) {
    matrix_t mat1;
    matrix_t mat2;

    s21_create_matrix(3, 3, &mat1);
    mat1.matrix[0][0] = 1;
    mat1.matrix[1][0] = 10;
    mat1.matrix[0][2] = 2;

    s21_create_matrix(3, 3, &mat2);
    mat2.matrix[0][0] = 1;
    mat2.matrix[1][0] = 10;
    mat2.matrix[0][2] = 2;

    ck_assert_int_eq(s21_eq_matrix(&mat1, &mat2), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(test_eq_2) {
    matrix_t mat1;
    matrix_t mat2;

    s21_create_matrix(3, 3, &mat1);
    mat1.matrix[0][0] = 0;
    mat1.matrix[1][0] = 10;
    mat1.matrix[0][2] = 2;

    s21_create_matrix(3, 3, &mat2);
    mat2.matrix[0][0] = 1;
    mat2.matrix[1][0] = 10;
    mat2.matrix[0][2] = 2;

    ck_assert_int_eq(s21_eq_matrix(&mat1, &mat2), FAILURE);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(test_eq_3) {
    matrix_t mat1;
    matrix_t mat2;

    s21_create_matrix(4, 3, &mat1);
    mat1.matrix[0][0] = 1;
    mat1.matrix[1][0] = 10;
    mat1.matrix[0][2] = 2;

    s21_create_matrix(3, 3, &mat2);
    mat2.matrix[0][0] = 1;
    mat2.matrix[1][0] = 10;
    mat2.matrix[0][2] = 2;

    ck_assert_int_eq(s21_eq_matrix(&mat1, &mat2), FAILURE);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(err1) {
    matrix_t mat;
    s21_create_matrix(3, 3, &mat);
    ck_assert_int_eq(FAILURE, s21_eq_matrix(&mat, NULL));
    s21_remove_matrix(&mat);
}
END_TEST

START_TEST(err2) {
    matrix_t mat;
    s21_create_matrix(3, 3, &mat);
    ck_assert_int_eq(FAILURE, s21_eq_matrix(NULL, &mat));
    s21_remove_matrix(&mat);
}
END_TEST

START_TEST(err3) { ck_assert_int_eq(FAILURE, s21_eq_matrix(NULL, NULL)); }
END_TEST

START_TEST(err4) {
    matrix_t mat1;
    matrix_t mat2;
    if (!s21_create_matrix(3, 3, &mat1)) {
        if (!s21_create_matrix(3, 3, &mat2)) {
            s21_remove_matrix(&mat2);
        }
        ck_assert_int_eq(FAILURE, s21_eq_matrix(&mat1, &mat2));
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(err5) {
    matrix_t mat1;
    matrix_t mat2;
    if (!s21_create_matrix(3, 3, &mat1)) {
        s21_remove_matrix(&mat1);
        if (!s21_create_matrix(3, 3, &mat2)) {
            ck_assert_int_eq(FAILURE, s21_eq_matrix(&mat1, &mat2));
            s21_remove_matrix(&mat2);
        }
    }
}
END_TEST

START_TEST(err6) {
    matrix_t mat1;
    matrix_t mat2;
    if (!s21_create_matrix(3, 3, &mat1)) {
        s21_remove_matrix(&mat1);
        if (!s21_create_matrix(3, 3, &mat2)) {
            s21_remove_matrix(&mat2);
            ck_assert_int_eq(FAILURE, s21_eq_matrix(&mat1, &mat2));
        }
    }
}
END_TEST

START_TEST(t1) {
    /**
     *  -1  -2  -3
     *   2   4   6
     *  -3  -6  -9
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(rows, columbs, &mat1);
    s21_create_matrix(rows, columbs, &mat2);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columbs; j++) {
            mat1.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
            mat2.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
        }
    }
    // assert
    ck_assert_double_eq_tol(mat1.matrix[0][0], mat2.matrix[0][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[0][1], mat2.matrix[0][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[0][2], mat2.matrix[0][2], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][0], mat2.matrix[1][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][1], mat2.matrix[1][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][2], mat2.matrix[1][2], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][0], mat2.matrix[2][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][1], mat2.matrix[2][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][2], mat2.matrix[2][2], ACCURACY_EQ);

    ck_assert_int_eq(SUCCESS, s21_eq_matrix(&mat1, &mat2));
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(t2) {
    /**
     *  -1   2  -3
     *   2   4   6
     *  -3   6  -9
     *   4   8   12
     */
    // arrange
    int rows = 4;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(rows, columbs, &mat1);
    s21_create_matrix(rows, columbs, &mat2);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columbs; j++) {
            mat1.matrix[i][j] = pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
            mat2.matrix[i][j] = pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
        }
    }
    // assert
    ck_assert_int_eq(SUCCESS, s21_eq_matrix(&mat1, &mat2));
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(t3) {
    /**
     *  -1   2  -3
     *   2   4   6
     *  -3   6  -9
     *   4   8   12
     *
     *  -1  -2  -3
     *   2   4   6
     *  -3  -6  -9
     */
    // arrange
    int rows = 4;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(rows, columbs, &mat1);
    s21_create_matrix(rows, columbs, &mat2);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columbs; j++) {
            mat1.matrix[i][j] = pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
            mat2.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
        }
    }

    // assert
    ck_assert_int_eq(FAILURE, s21_eq_matrix(&mat1, &mat2));
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(t4) {
    /**
     *  -1   2  -3
     *   2   4   6
     *  -3   6  -9
     *   4   8   12
     *
     *  -1  -2  -3
     *   2   4   6
     *  -3  -6  -9
     *   4   8   12
     */
    // arrange
    int rows = 4;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(rows, columbs, &mat1);
    s21_create_matrix(rows, columbs, &mat2);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columbs; j++) {
            mat1.matrix[i][j] = pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
            mat2.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
        }
    }
    // assert
    ck_assert_int_eq(FAILURE, s21_eq_matrix(&mat1, &mat2));
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(t5) {
    /**
     *  -1   2  -3
     *   2   4   6
     *  -3   6  -9
     *   4   8   12
     *
     *  -1  -2  -3
     *   2   4   6
     *  -3  -6  -9
     */
    // arrange
    int rows1 = 4;
    int rows2 = 3;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(rows1, columbs, &mat1);
    s21_create_matrix(rows2, columbs, &mat2);

    for (int j = 0; j < columbs; j++) {
        for (int i = 0; i < rows1; i++) {
            mat1.matrix[i][j] = pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
        }
        for (int i = 0; i < rows2; i++) {
            mat2.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
        }
    }

    // assert
    ck_assert_int_eq(FAILURE, s21_eq_matrix(&mat1, &mat2));
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(t6) {
    /**
     *  0.001     0.0001      0.00001
     *  0.000001  0.0000001   0.000001
     *  0.00001   0.0001      0.001
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(rows, columbs, &mat1);
    s21_create_matrix(rows, columbs, &mat2);

    mat1.matrix[0][0] = 0.001;
    mat1.matrix[0][1] = 0.0001;
    mat1.matrix[0][2] = 0.00001;
    mat1.matrix[1][0] = 0.000001;
    mat1.matrix[1][1] = 0.0000001;
    mat1.matrix[1][2] = 0.000001;
    mat1.matrix[2][0] = 0.00001;
    mat1.matrix[2][1] = 0.0001;
    mat1.matrix[2][2] = 0.001;

    mat2.matrix[0][0] = 0.001;
    mat2.matrix[0][1] = 0.0001;
    mat2.matrix[0][2] = 0.00001;
    mat2.matrix[1][0] = 0.000001;
    mat2.matrix[1][1] = 0.0000001;
    mat2.matrix[1][2] = 0.000001;
    mat2.matrix[2][0] = 0.00001;
    mat2.matrix[2][1] = 0.0001;
    mat2.matrix[2][2] = 0.001;

    // assert
    ck_assert_int_eq(SUCCESS, s21_eq_matrix(&mat1, &mat2));
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(t7) {
    /**
     *  0.001         0.0001          0.00001
     *  0.000001      0.0000001       0.00000001
     *  0.000000001   0.0000000001    0.00000000001
     *
     *  0.001         0.0001          0.00001
     *  0.000001      0.0000001       0.00000005
     *  0.00000002    0.0             0.0000000999
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(rows, columbs, &mat1);
    s21_create_matrix(rows, columbs, &mat2);

    mat1.matrix[0][0] = 0.001;
    mat1.matrix[0][1] = 0.0001;
    mat1.matrix[0][2] = 0.00001;
    mat1.matrix[1][0] = 0.000001;
    mat1.matrix[1][1] = 0.0000001;
    mat1.matrix[1][2] = 0.00000001;
    mat1.matrix[2][0] = 0.000000001;
    mat1.matrix[2][1] = 0.0000000001;
    mat1.matrix[2][2] = 0.00000000001;

    mat2.matrix[0][0] = 0.001;
    mat2.matrix[0][1] = 0.0001;
    mat2.matrix[0][2] = 0.00001;
    mat2.matrix[1][0] = 0.000001;
    mat2.matrix[1][1] = 0.0000001;
    mat2.matrix[1][2] = 0.00000005;
    mat2.matrix[2][0] = 0.00000002;
    mat2.matrix[2][1] = 0.0;
    mat2.matrix[2][2] = 0.0000000999;

    // assert
    ck_assert_int_eq(SUCCESS, s21_eq_matrix(&mat1, &mat2));
    ck_assert_double_eq_tol(mat1.matrix[0][0], mat2.matrix[0][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[0][1], mat2.matrix[0][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[0][2], mat2.matrix[0][2], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][0], mat2.matrix[1][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][1], mat2.matrix[1][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][2], mat2.matrix[1][2], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][0], mat2.matrix[2][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][1], mat2.matrix[2][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][2], mat2.matrix[2][2], ACCURACY_EQ);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(t8) {
    /**
     *   0.001     -0.0001       0.00001
     *  -0.000001   0.0000001   -0.000001
     *   0.00001   -0.0001       0.001
     *
     *   0.001        -0.0001      0.00001
     *  -0.00000101    0.0000001   0.00000005
     *  -0.00000002    0.0         0.0000000999
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    matrix_t mat2;
    s21_create_matrix(rows, columbs, &mat1);
    s21_create_matrix(rows, columbs, &mat2);

    mat1.matrix[0][0] = 0.001;
    mat1.matrix[0][1] = -0.0001;
    mat1.matrix[0][2] = 0.00001;
    mat1.matrix[1][0] = -0.000001;
    mat1.matrix[1][1] = 0.0000001;
    mat1.matrix[1][2] = -0.00000001;
    mat1.matrix[2][0] = 0.000000001;
    mat1.matrix[2][1] = -0.0000000001;
    mat1.matrix[2][2] = 0.00000000001;

    mat2.matrix[0][0] = 0.001;
    mat2.matrix[0][1] = -0.0001;
    mat2.matrix[0][2] = 0.00001;
    mat2.matrix[1][0] = -0.00000101;
    mat2.matrix[1][1] = 0.0000001;
    mat2.matrix[1][2] = 0.00000005;
    mat2.matrix[2][0] = -0.00000002;
    mat2.matrix[2][1] = 0;
    mat2.matrix[2][2] = 0.0000000999;

    // assert
    ck_assert_int_eq(SUCCESS, s21_eq_matrix(&mat1, &mat2));
    ck_assert_double_eq_tol(mat1.matrix[0][0], mat2.matrix[0][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[0][1], mat2.matrix[0][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[0][2], mat2.matrix[0][2], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][0], mat2.matrix[1][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][1], mat2.matrix[1][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[1][2], mat2.matrix[1][2], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][0], mat2.matrix[2][0], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][1], mat2.matrix[2][1], ACCURACY_EQ);
    ck_assert_double_eq_tol(mat1.matrix[2][2], mat2.matrix[2][2], ACCURACY_EQ);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(s21_eq_matrix_0) {
    // success with initialized values
    matrix_t A = {0};
    matrix_t B = {0};
    s21_create_matrix(5, 5, &A);
    A.rows = 0;
    A.columns = 0;
    s21_create_matrix(5, 5, &B);
    ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_eq_matrix_00) {
    // success with initialized values
    matrix_t A = {0};
    matrix_t B = {0};
    s21_create_matrix(5, 5, &A);
    A.columns = 0;
    s21_create_matrix(5, 5, &B);
    ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_eq_matrix_4) {
    // failure with different dimensions of matrices
    matrix_t A = {0};
    matrix_t B = {0};
    s21_create_matrix(5, 5, &A);
    s21_create_matrix(3, 4, &B);
    ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_eq_matrix_5) {
    // failure with FAILURE
    matrix_t A = {0};
    matrix_t B = {0};
    s21_create_matrix(5, 5, &A);
    ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
    s21_remove_matrix(&A);
}
END_TEST

Suite *eq_suite(void) {
    Suite *s = suite_create("eq_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_eq_1);
    tcase_add_test(tc_core, test_eq_2);
    tcase_add_test(tc_core, test_eq_3);

    tcase_add_test(tc_core, err1);
    tcase_add_test(tc_core, err2);
    tcase_add_test(tc_core, err3);
    tcase_add_test(tc_core, err4);
    tcase_add_test(tc_core, err5);
    tcase_add_test(tc_core, err6);

    tcase_add_test(tc_core, t1);
    tcase_add_test(tc_core, t2);
    tcase_add_test(tc_core, t3);
    tcase_add_test(tc_core, t4);
    tcase_add_test(tc_core, t5);
    tcase_add_test(tc_core, t6);
    tcase_add_test(tc_core, t7);
    tcase_add_test(tc_core, t8);

    tcase_add_test(tc_core, s21_eq_matrix_0);
    tcase_add_test(tc_core, s21_eq_matrix_00);
    tcase_add_test(tc_core, s21_eq_matrix_4);
    tcase_add_test(tc_core, s21_eq_matrix_5);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_eq_matrix(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = eq_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
