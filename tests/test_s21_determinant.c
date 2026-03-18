#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_determinant_1) {
    matrix_t mat1;
    s21_create_matrix(3, 3, &mat1);
    mat1.matrix[0][0] = 2;
    mat1.matrix[0][1] = 5;
    mat1.matrix[0][2] = 7;
    mat1.matrix[1][0] = 6;
    mat1.matrix[1][1] = 3;
    mat1.matrix[1][2] = 4;
    mat1.matrix[2][0] = 5;
    mat1.matrix[2][1] = -2;
    mat1.matrix[2][2] = -3;

    double act;

    ck_assert_double_eq(s21_determinant(&mat1, &act), OK);
    ck_assert_double_eq(act, -1);

    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(test_determinant_2) {
    matrix_t mat1;
    s21_create_matrix(3, 4, &mat1);

    double det;
    int act_result = s21_determinant(&mat1, &det);
    int exp_result = CALC_ERROR;

    ck_assert_int_eq(act_result, exp_result);

    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(err1) {
    matrix_t mat1;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_determinant(&mat1, NULL));
}
END_TEST

START_TEST(err2) {
    double result;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_determinant(NULL, &result));
}
END_TEST

START_TEST(err4) {
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_determinant(NULL, NULL));
}
END_TEST

START_TEST(err5) {
    matrix_t mat1;
    double result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        s21_remove_matrix(&mat1);
        ck_assert_int_eq(WR_MATRIX_ERROR, s21_determinant(&mat1, &result));
    }
}
END_TEST

START_TEST(err7) {  // 3x5
    matrix_t mat1;
    double result;
    if (!s21_create_matrix(3, 5, &mat1)) {
        ck_assert_int_eq(CALC_ERROR, s21_determinant(&mat1, &result));
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(err8) {  // 7x3
    matrix_t mat1;
    double result;
    if (!s21_create_matrix(7, 3, &mat1)) {
        ck_assert_int_eq(CALC_ERROR, s21_determinant(&mat1, &result));
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t1) {
    /**
     *  -3  -6   -9
     *   6   12   18
     *  -9  -18  -27
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    double result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columbs; j++) {
                mat1.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1) * 3;
            }
        }
        // assert
        error = s21_determinant(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result, 0);

        s21_remove_matrix(&mat1);
    }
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
    int columbs = 4;
    matrix_t mat1;
    double result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columbs; j++) {
                mat1.matrix[i][j] =
                    pow(-1, (i + 1) * (j + 1)) * (i + 1) * (j + 1);
            }
        }
        // assert
        error = s21_determinant(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result, 0);

        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t3) {
    int rows = 1;
    int columbs = 1;
    matrix_t mat1;
    double result = 0;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        mat1.matrix[0][0] = 8;

        // assert
        error = s21_determinant(&mat1, &result);
        ck_assert_int_eq(OK, error);

        ck_assert_double_eq(result, 8);

        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t4) {
    int rows = 5;
    int columbs = 5;
    matrix_t mat1;
    double result;
    double res;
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
        mat1.matrix[2][0] = 94654.1231468;
        mat1.matrix[2][1] = 881.7777;
        mat1.matrix[2][2] = -124868;
        mat1.matrix[2][3] = -3481.4621;
        mat1.matrix[2][4] = 500;
        mat1.matrix[3][0] = 1.000000001;
        mat1.matrix[3][1] = -7946;
        mat1.matrix[3][2] = -2456546;
        mat1.matrix[3][3] = -7135.11111111;
        mat1.matrix[3][4] = 1011.64331;
        mat1.matrix[4][0] = 1.000000001;
        mat1.matrix[4][1] = -763146;
        mat1.matrix[4][2] = -2546;
        mat1.matrix[4][3] = -7135.22211111;
        mat1.matrix[4][4] = 1011.64331;

        res = -3.5528964488536425913909248e+25;

        // assert
        error = s21_determinant(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_ldouble_eq_tol(result, res, ACCURACY_EQ);

        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t5) {
    int rows = 2;
    int columbs = 2;
    matrix_t mat1;
    double result = 0;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        mat1.matrix[0][0] = 8;
        mat1.matrix[0][1] = 44;
        mat1.matrix[1][0] = 5;
        mat1.matrix[1][1] = 6;

        // assert
        error = s21_determinant(&mat1, &result);
        ck_assert_int_eq(OK, error);

        ck_assert_double_eq(result, -172);

        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(s21_determinant_2) {
    // failure with non-square matrix
    matrix_t A = {0};
    double det = 0;
    s21_create_matrix(3, 2, &A);
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.columns; j++) {
            A.matrix[i][j] = i + j + 2;
        }
    }
    ck_assert_int_eq(s21_determinant(&A, &det), CALC_ERROR);
    s21_remove_matrix(&A);
}
END_TEST
START_TEST(s21_determinant_02) {
    int res = 0;
    double determ = 0.0;
    matrix_t A = {0};
    s21_create_matrix(1, 2, &A);

    res = s21_determinant(&A, &determ);
    ck_assert_int_eq(res, CALC_ERROR);
    s21_remove_matrix(&A);
}
END_TEST
START_TEST(s21_determinant_3) {
    // success with task reference values
    matrix_t A = {0};
    double det = 0;
    s21_create_matrix(3, 3, &A);
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.columns; j++) {
            A.matrix[i][j] = i + j + 2;
        }
    }
    ck_assert_int_eq(s21_determinant(&A, &det), OK);
    ck_assert_double_eq(det, 0);
    s21_remove_matrix(&A);
}
END_TEST
START_TEST(s21_determinant_03) {
    double determ = 0.0;
    matrix_t A = {0};

    s21_create_matrix(1, 1, &A);
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.columns; j++) {
            A.matrix[i][j] = i + j + 1;
        }
    }

    s21_determinant(&A, &determ);
    ck_assert_double_eq(determ, 1.0);
    s21_remove_matrix(&A);
}
END_TEST
START_TEST(s21_determinant_4) {
    // success with 2x2 matrix
    matrix_t A = {0};
    double det = 0;
    s21_create_matrix(2, 2, &A);
    A.matrix[0][0] = 3;
    A.matrix[0][1] = 6;
    A.matrix[1][0] = 9;
    A.matrix[1][1] = 12;

    ck_assert_int_eq(s21_determinant(&A, &det), OK);
    ck_assert_double_eq(det, -18);
    s21_remove_matrix(&A);
}
END_TEST
START_TEST(s21_determinant_null_pointer) {
    // WR_MATRIX_ERROR
    double result;
    ck_assert_int_eq(s21_determinant(NULL, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_determinant_null_pointer_res) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(2, 2, &A);
    ck_assert_int_eq(s21_determinant(&A, NULL), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_determinant_null_pointer_matrix) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.matrix = NULL;
    double result;
    ck_assert_int_eq(s21_determinant(&A, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_determinant_null_pointer_rows) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.rows = 3;
    A.columns = 3;
    A.matrix = (double **)malloc(3 * sizeof(double *));
    A.matrix[0] = NULL;
    A.matrix[1] = NULL;
    A.matrix[2] = NULL;
    double result;
    ck_assert_int_eq(s21_determinant(&A, &result), WR_MATRIX_ERROR);
    free(A.matrix);
}
END_TEST

START_TEST(s21_determinant_04) {
    double determ = 0.0;
    matrix_t A = {0};

    s21_create_matrix(3, 3, &A);
    A.matrix[0][0] = 4000.87;
    A.matrix[0][1] = 454.0;
    A.matrix[0][2] = 4.0;
    A.matrix[1][0] = 2.0;
    A.matrix[1][1] = 1.897;
    A.matrix[1][2] = 3.0;
    A.matrix[2][0] = 0.000087;
    A.matrix[2][1] = 2.5668;
    A.matrix[2][2] = 1.0;

    s21_determinant(&A, &determ);
    ck_assert_double_eq_tol(determ, -24105.996724156, ACCURACY_EQ);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_determinant_5) {
    // success with 1x1 matrix
    matrix_t A = {0};
    double det = 0;
    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = 21;
    ck_assert_int_eq(s21_determinant(&A, &det), OK);
    ck_assert_double_eq(det, 21);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_determinant_05) {
    double determ = 0.0;
    matrix_t A = {0};

    s21_create_matrix(2, 2, &A);
    A.matrix[0][0] = -677700.0;
    A.matrix[0][1] = 654.0;
    A.matrix[1][0] = 2.0;
    A.matrix[1][1] = -0.00001;

    s21_determinant(&A, &determ);
    ck_assert_double_eq(determ, -1301.223);
    s21_remove_matrix(&A);
}
END_TEST

Suite *determinant_suite(void) {
    Suite *s = suite_create("determinant_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_determinant_1);
    tcase_add_test(tc_core, test_determinant_2);

    tcase_add_test(tc_core, err1);
    tcase_add_test(tc_core, err2);

    tcase_add_test(tc_core, err4);
    tcase_add_test(tc_core, err5);

    tcase_add_test(tc_core, err7);
    tcase_add_test(tc_core, err8);
    tcase_add_test(tc_core, t1);
    tcase_add_test(tc_core, t2);
    tcase_add_test(tc_core, t3);
    tcase_add_test(tc_core, t4);
    tcase_add_test(tc_core, t5);

    tcase_add_test(tc_core, s21_determinant_null_pointer);
    tcase_add_test(tc_core, s21_determinant_null_pointer_res);
    tcase_add_test(tc_core, s21_determinant_null_pointer_matrix);
    tcase_add_test(tc_core, s21_determinant_null_pointer_rows);

    tcase_add_test(tc_core, s21_determinant_2);
    tcase_add_test(tc_core, s21_determinant_02);
    tcase_add_test(tc_core, s21_determinant_3);
    tcase_add_test(tc_core, s21_determinant_03);
    tcase_add_test(tc_core, s21_determinant_4);
    tcase_add_test(tc_core, s21_determinant_04);
    tcase_add_test(tc_core, s21_determinant_5);
    tcase_add_test(tc_core, s21_determinant_05);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_determinant(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = determinant_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
