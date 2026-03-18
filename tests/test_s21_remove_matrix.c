#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_remove_1) {
    matrix_t mat;
    int status = s21_create_matrix(3, 2, &mat);
    mat.matrix[0][0] = 1;
    mat.matrix[1][0] = 10;
    s21_remove_matrix(&mat);

    ck_assert_int_eq(status, OK);
    ck_assert_ptr_null(mat.matrix);
}
END_TEST

START_TEST(err1) { s21_remove_matrix(NULL); }
END_TEST

START_TEST(err2) {
    matrix_t mat;
    ck_assert_int_eq(OK, s21_create_matrix(3, 3, &mat));
    s21_remove_matrix(&mat);
    ck_assert_ptr_null(mat.matrix);
    s21_remove_matrix(&mat);
}
END_TEST

START_TEST(t1) {
    /**
     * 0 0 0
     * 0 0 0
     * 0 0 0
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat;

    // assert
    s21_create_matrix(rows, columbs, &mat);
    s21_remove_matrix(&mat);
    ck_assert_int_eq(0, mat.rows);
    ck_assert_int_eq(0, mat.columns);
    ck_assert_ptr_null(mat.matrix);
}
END_TEST

START_TEST(t2) {
    /**
     * 0 0 0 0 0
     * 0 0 0 0 0
     */
    // arrange
    int rows = 2;
    int columbs = 5;
    matrix_t mat;

    // assert
    s21_create_matrix(rows, columbs, &mat);
    s21_remove_matrix(&mat);
    ck_assert_int_eq(0, mat.rows);
    ck_assert_int_eq(0, mat.columns);
    ck_assert_ptr_null(mat.matrix);
}
END_TEST

START_TEST(t3) {
    /**
     * 0
     * 0
     * 0
     * 0
     * 0
     * 0
     * 0
     * 0
     */
    // arrange
    int rows = 8;
    int columbs = 1;
    matrix_t mat;

    // assert
    s21_create_matrix(rows, columbs, &mat);
    s21_remove_matrix(&mat);
    ck_assert_int_eq(0, mat.rows);
    ck_assert_int_eq(0, mat.columns);
    ck_assert_ptr_null(mat.matrix);
}
END_TEST

START_TEST(s21_remove_matrix_1) {
    // success remove
    matrix_t A = {0};
    s21_create_matrix(5, 5, &A);
    s21_remove_matrix(&A);
    ck_assert_ptr_null(A.matrix);
}
END_TEST

START_TEST(s21_remove_matrix_01) {
    int res = 0;
    matrix_t A = {0};

    res = s21_create_matrix(2, 2, &A);
    s21_remove_matrix(&A);
    if (A.matrix != NULL) {
        res = WR_MATRIX_ERROR;
    }
    ck_assert_int_eq(res, OK);
}
END_TEST

START_TEST(s21_remove_matrix_2) {
    // failure null
    s21_remove_matrix(NULL);
    ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(s21_remove_matrix_02) {
    int res = 0;
    matrix_t A = {0};

    res = s21_create_matrix(1, 1, &A);
    s21_remove_matrix(&A);
    if (A.matrix != NULL) {
        res = WR_MATRIX_ERROR;
    }
    ck_assert_int_eq(res, OK);
}
END_TEST

START_TEST(s21_remove_matrix_3) {
    // failure
    matrix_t A = {0};
    s21_remove_matrix(&A);
    ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(s21_remove_matrix_03) {
    int res = 0;
    matrix_t A = {0};

    res = s21_create_matrix(3, 2, &A);
    s21_remove_matrix(&A);
    if (A.matrix != NULL) {
        res = WR_MATRIX_ERROR;
    }
    ck_assert_int_eq(res, OK);
}
END_TEST

START_TEST(s21_remove_matrix_04) {
    int res = 0;
    matrix_t A = {0};

    res = s21_create_matrix(3, 4, &A);
    s21_remove_matrix(&A);
    if (A.matrix != NULL) {
        res = WR_MATRIX_ERROR;
    }
    ck_assert_int_eq(res, OK);
}
END_TEST

START_TEST(s21_remove_matrix_05) {
    int res = 0;
    matrix_t A = {0};

    res = s21_create_matrix(3, 2, &A);
    s21_remove_matrix(&A);
    if (A.matrix != NULL) {
        res = WR_MATRIX_ERROR;
    }
    ck_assert_int_eq(res, OK);
}
END_TEST

START_TEST(s21_remove_null_pointer) {
    // INCORRECT_MATRIX
    s21_remove_matrix(NULL);
    ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(s21_remove_null_pointer_matrix) {
    // A.matrix = NULL
    matrix_t A;
    A.matrix = NULL;
    s21_remove_matrix(&A);
    ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(s21_remove_normal) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    s21_remove_matrix(&A);
    ck_assert_ptr_eq(A.matrix, NULL);
}
END_TEST

Suite *remove_suite(void) {
    Suite *s = suite_create("remove_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_remove_1);

    tcase_add_test(tc_core, err1);
    tcase_add_test(tc_core, err2);
    tcase_add_test(tc_core, t1);
    tcase_add_test(tc_core, t2);
    tcase_add_test(tc_core, t3);

    tcase_add_test(tc_core, s21_remove_matrix_1);
    tcase_add_test(tc_core, s21_remove_matrix_01);
    tcase_add_test(tc_core, s21_remove_matrix_2);
    tcase_add_test(tc_core, s21_remove_matrix_02);
    tcase_add_test(tc_core, s21_remove_matrix_3);
    tcase_add_test(tc_core, s21_remove_matrix_03);
    tcase_add_test(tc_core, s21_remove_matrix_04);
    tcase_add_test(tc_core, s21_remove_matrix_05);
    tcase_add_test(tc_core, s21_remove_null_pointer);
    tcase_add_test(tc_core, s21_remove_null_pointer_matrix);
    tcase_add_test(tc_core, s21_remove_normal);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_remove_matrix(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = remove_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
