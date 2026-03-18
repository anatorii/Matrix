#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_create_1) {
    matrix_t m;
    ck_assert_int_eq(s21_create_matrix(3, 3, &m), OK);
    s21_remove_matrix(&m);
}
END_TEST

START_TEST(err1) {
    matrix_t mat;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_create_matrix(0, 3, &mat));
}
END_TEST

START_TEST(err2) {
    matrix_t mat;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_create_matrix(3, 0, &mat));
}
END_TEST

START_TEST(err3) {
    matrix_t mat;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_create_matrix(0, 0, &mat));
}
END_TEST

START_TEST(err4) {
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_create_matrix(3, 3, NULL));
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
    ck_assert_int_eq(OK, s21_create_matrix(rows, columbs, &mat));
    ck_assert_int_eq(rows, mat.rows);
    ck_assert_int_eq(columbs, mat.columns);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columbs; j++) {
            ck_assert_double_eq(0, mat.matrix[i][j]);
        }
    }

    s21_remove_matrix(&mat);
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
    ck_assert_int_eq(OK, s21_create_matrix(rows, columbs, &mat));
    ck_assert_int_eq(rows, mat.rows);
    ck_assert_int_eq(columbs, mat.columns);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columbs; j++) {
            ck_assert_double_eq(0, mat.matrix[i][j]);
        }
    }

    s21_remove_matrix(&mat);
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
    ck_assert_int_eq(OK, s21_create_matrix(rows, columbs, &mat));
    ck_assert_int_eq(rows, mat.rows);
    ck_assert_int_eq(columbs, mat.columns);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columbs; j++) {
            ck_assert_double_eq(0, mat.matrix[i][j]);
        }
    }

    s21_remove_matrix(&mat);
}
END_TEST

START_TEST(create_1) {
    const int rows = 1;
    const int cols = 10;
    matrix_t m = {0};
    ck_assert_int_eq(s21_create_matrix(rows, cols, &m), OK);
    s21_remove_matrix(&m);
}
END_TEST

START_TEST(create_2) {
    const int rows = 10;
    const int cols = 1;

    matrix_t m = {0};
    ck_assert_int_eq(s21_create_matrix(rows, cols, &m), OK);
    s21_remove_matrix(&m);
}
END_TEST

START_TEST(create_3) {
    const int rows = -1;
    const int cols = -1;

    matrix_t m = {0};
    ck_assert_int_eq(s21_create_matrix(rows, cols, &m), WR_MATRIX_ERROR);
    s21_remove_matrix(&m);
}
END_TEST

START_TEST(create_4) {
    const int rows = 10;
    const int cols = 0;

    matrix_t m = {0};
    ck_assert_int_eq(s21_create_matrix(rows, cols, &m), WR_MATRIX_ERROR);
    s21_remove_matrix(&m);
}
END_TEST

START_TEST(create_5) {
    const int rows = 0;
    const int cols = 10;

    matrix_t m = {0};
    ck_assert_int_eq(s21_create_matrix(rows, cols, &m), WR_MATRIX_ERROR);
    s21_remove_matrix(&m);
}
END_TEST

START_TEST(create_6) {
    const int rows = 50;
    const int cols = 50;

    matrix_t m = {0};
    ck_assert_int_eq(s21_create_matrix(rows, cols, &m), OK);
    s21_remove_matrix(&m);
}
END_TEST

START_TEST(create_7) {
    const int rows = 0;
    const int cols = 10;

    ck_assert_int_eq(s21_create_matrix(rows, cols, NULL), WR_MATRIX_ERROR);
}
END_TEST

Suite *create_suite(void) {
    Suite *s = suite_create("create_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_create_1);

    tcase_add_test(tc_core, err1);
    tcase_add_test(tc_core, err2);
    tcase_add_test(tc_core, err3);
    tcase_add_test(tc_core, err4);
    tcase_add_test(tc_core, t1);
    tcase_add_test(tc_core, t2);
    tcase_add_test(tc_core, t3);

    tcase_add_test(tc_core, create_1);
    tcase_add_test(tc_core, create_2);
    tcase_add_test(tc_core, create_3);
    tcase_add_test(tc_core, create_4);
    tcase_add_test(tc_core, create_5);
    tcase_add_test(tc_core, create_6);
    tcase_add_test(tc_core, create_7);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_create_matrix(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = create_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
