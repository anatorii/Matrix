#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_inverse_1) {
    matrix_t mat1 = {0};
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

    matrix_t exp = {0};
    s21_create_matrix(3, 3, &exp);
    exp.matrix[0][0] = 1;
    exp.matrix[0][1] = -1;
    exp.matrix[0][2] = 1;
    exp.matrix[1][0] = -38;
    exp.matrix[1][1] = 41;
    exp.matrix[1][2] = -34;
    exp.matrix[2][0] = 27;
    exp.matrix[2][1] = -29;
    exp.matrix[2][2] = 24;

    matrix_t act = {0};
    s21_inverse_matrix(&mat1, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_inverse_2) {
    matrix_t mat1 = {0};
    s21_create_matrix(0, 0, &mat1);

    matrix_t act = {0};
    ck_assert_int_eq(s21_inverse_matrix(&mat1, &act), WR_MATRIX_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_inverse_3) {
    matrix_t mat1 = {0};
    s21_create_matrix(3, 4, &mat1);

    matrix_t act = {0};
    ck_assert_int_eq(s21_inverse_matrix(&mat1, &act), CALC_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_inverse_4) {
    matrix_t mat1 = {0};
    s21_create_matrix(3, 4, &mat1);
    mat1.matrix[0][0] = 4;
    mat1.matrix[0][1] = 2;
    mat1.matrix[1][0] = 10;
    mat1.matrix[1][1] = 5;

    matrix_t act = {0};
    ck_assert_int_eq(s21_inverse_matrix(&mat1, &act), CALC_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_inverse_5) {
    matrix_t mat1 = {0};
    s21_create_matrix(1, 1, &mat1);
    mat1.matrix[0][0] = 7;

    matrix_t exp = {0};
    s21_create_matrix(1, 1, &exp);
    exp.matrix[0][0] = 1.0 / 7.0;

    matrix_t act = {0};
    s21_inverse_matrix(&mat1, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(err1) {
    matrix_variable(m1);
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_inverse_matrix(&m1, NULL));
}
END_TEST

START_TEST(err2) {
    matrix_variable(result);
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_inverse_matrix(NULL, &result));
}
END_TEST

START_TEST(err4) {
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_inverse_matrix(NULL, NULL));
}
END_TEST

START_TEST(err5) {
    matrix_t m1, result;
    if (!s21_create_matrix(3, 3, &m1)) {
        s21_remove_matrix(&m1);
        ck_assert_int_eq(WR_MATRIX_ERROR, s21_inverse_matrix(&m1, &result));
    }
}
END_TEST

START_TEST(err7) {  // 3x5
    matrix_t m1, result;
    if (!s21_create_matrix(3, 5, &m1)) {
        ck_assert_int_eq(CALC_ERROR, s21_inverse_matrix(&m1, &result));
        s21_remove_matrix(&m1);
    }
}
END_TEST

START_TEST(err8) {  // 7x3
    matrix_t m1, result;
    if (!s21_create_matrix(7, 3, &m1)) {
        ck_assert_int_eq(CALC_ERROR, s21_inverse_matrix(&m1, &result));
        s21_remove_matrix(&m1);
    }
}
END_TEST

START_TEST(err9) {
    /**
     *  -3  -6   -9
     *   6   12   18
     *  -9  -18  -27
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
                mat1.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1) * 3;
            }
        }
        // assert
        error = s21_inverse_matrix(&mat1, &result);
        ck_assert_int_eq(CALC_ERROR, error);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t1) {
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        mat1.matrix[0][0] = 15;
        mat1.matrix[0][1] = 165.1;
        mat1.matrix[0][2] = 984;
        mat1.matrix[1][0] = -184;
        mat1.matrix[1][1] = 9446;
        mat1.matrix[1][2] = -494.055;
        mat1.matrix[2][0] = 445;
        mat1.matrix[2][1] = 135.54;
        mat1.matrix[2][2] = 648;

        // assert
        error = s21_inverse_matrix(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq_tol(result.matrix[0][0], -1.5149711102115e-3,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][1], -6.46e-6, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][2], 0.002295586313,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][0], 2.463491e-5, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][1], 1.048243282e-4,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][2], 4.2512702776e-5,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][0], 0.0010352208769,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][1], -1.7489426e-5,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][2], -4.212666863e-5,
                                ACCURACY_EQ);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t2) {
    // arrange
    int rows = 4;
    int columbs = 4;
    matrix_t mat1;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        mat1.matrix[0][0] = 3;
        mat1.matrix[0][1] = 4;
        mat1.matrix[0][2] = 23;
        mat1.matrix[0][3] = 44;
        mat1.matrix[1][0] = 63;
        mat1.matrix[1][1] = 45;
        mat1.matrix[1][2] = 52;
        mat1.matrix[1][3] = -44;
        mat1.matrix[2][0] = 453;
        mat1.matrix[2][1] = -14;
        mat1.matrix[2][2] = 1;
        mat1.matrix[2][3] = 5;
        mat1.matrix[3][0] = 87;
        mat1.matrix[3][1] = 45;
        mat1.matrix[3][2] = 115;
        mat1.matrix[3][3] = -14;
        // assert
        error = s21_inverse_matrix(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq_tol(result.matrix[0][0], 0.000932559197852838,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][1], 0.00145294216742607,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][2], 0.00216487583437313,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][3], -0.000862319392096906,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][0], 0.0384750138661216,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][1], 0.0476284383696308,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][2], -0.00126677353179257,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][3], -0.0292203247009548,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][0], -0.0126243278199766,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][1], -0.0190625021754937,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][2], -0.00107746536014388,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[2][3], 0.0198494532030024,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[3][0], 0.0257650410636686,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[3][1], 0.00553556750126259,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[3][2], 0.000530776588803638,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[3][3], -0.00766066287929422,
                                ACCURACY_EQ);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t3) {
    int rows = 2;
    int columbs = 2;
    matrix_t mat1;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        mat1.matrix[0][0] = 8;
        mat1.matrix[0][1] = 44;
        mat1.matrix[1][0] = 5;
        mat1.matrix[1][1] = 6;

        // assert
        error = s21_inverse_matrix(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq_tol(result.matrix[0][0], -0.03488372, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][1], 0.255813953, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][0], 0.029069767, ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][1], -0.0465116279,
                                ACCURACY_EQ);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(s21_inverse_matrix_0) {
    int res = 0;
    matrix_t A = {0};
    matrix_t Z = {0};
    matrix_t X = {0};

    s21_create_matrix(3, 3, &A);
    A.matrix[0][0] = 2;
    A.matrix[0][1] = 5;
    A.matrix[0][2] = 7;
    A.matrix[1][0] = 6;
    A.matrix[1][1] = 3;
    A.matrix[1][2] = 4;
    A.matrix[2][0] = 5;
    A.matrix[2][1] = -2;
    A.matrix[2][2] = -3;

    s21_create_matrix(3, 3, &X);
    X.matrix[0][0] = 1;
    X.matrix[0][1] = -1;
    X.matrix[0][2] = 1;
    X.matrix[1][0] = -38;
    X.matrix[1][1] = 41;
    X.matrix[1][2] = -34;
    X.matrix[2][0] = 27;
    X.matrix[2][1] = -29;
    X.matrix[2][2] = 24;
    s21_inverse_matrix(&A, &Z);

    res = s21_eq_matrix(&X, &Z);

    s21_remove_matrix(&A);
    s21_remove_matrix(&X);
    s21_remove_matrix(&Z);

    ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(s21_inverse_matrix_1) {
    // failure with WR_MATRIX_ERROR
    matrix_t A = {0};
    matrix_t result = {0};
    ck_assert_int_eq(s21_inverse_matrix(&A, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_inverse_matrix_02) {
    int res;
    matrix_t A = {0};
    matrix_t Z = {0};

    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = 2;

    res = s21_inverse_matrix(&A, &Z);

    ck_assert_double_eq_tol(Z.matrix[0][0], 1 / A.matrix[0][0], ACCURACY_EQ);
    ck_assert_int_eq(res, OK);

    s21_remove_matrix(&A);
    s21_remove_matrix(&Z);
}
END_TEST

START_TEST(s21_inverse_matrix_4) {
    // success matrix 1x1
    matrix_t A = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(1, 1, &A);
    s21_create_matrix(1, 1, &eq_matrix);
    A.matrix[0][0] = 21;
    eq_matrix.matrix[0][0] = 1.0 / 21.0;
    ck_assert_int_eq(s21_inverse_matrix(&A, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_inverse_matrix_5) {
    // success with task reference values
    matrix_t A = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &eq_matrix);
    A.matrix[0][0] = 2, A.matrix[0][1] = 5, A.matrix[0][2] = 7;
    A.matrix[1][0] = 6, A.matrix[1][1] = 3, A.matrix[1][2] = 4;
    A.matrix[2][0] = 5, A.matrix[2][1] = -2, A.matrix[2][2] = -3;
    eq_matrix.matrix[0][0] = 1, eq_matrix.matrix[0][1] = -1,
    eq_matrix.matrix[0][2] = 1;
    eq_matrix.matrix[1][0] = -38, eq_matrix.matrix[1][1] = 41,
    eq_matrix.matrix[1][2] = -34;
    eq_matrix.matrix[2][0] = 27, eq_matrix.matrix[2][1] = -29,
    eq_matrix.matrix[2][2] = 24;
    ck_assert_int_eq(s21_inverse_matrix(&A, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_inverse_matrix_06) {
    int res = 0;
    matrix_t A = {0};
    matrix_t Z = {0};
    matrix_t X = {0};

    s21_create_matrix(3, 3, &A);
    A.matrix[0][0] = 1.0;
    A.matrix[0][1] = 2.0;
    A.matrix[0][2] = 3.0;
    A.matrix[1][0] = 4.0;
    A.matrix[1][1] = 5.0;
    A.matrix[1][2] = 6.0;
    A.matrix[2][0] = 8.0;
    A.matrix[2][1] = 6.0;
    A.matrix[2][2] = 9.0;

    s21_inverse_matrix(&A, &Z);

    s21_create_matrix(3, 3, &X);

    X.matrix[0][0] = -3.0 / 5.0;
    X.matrix[0][1] = 0.0;
    X.matrix[0][2] = 1.0 / 5.0;

    X.matrix[1][0] = -4.0 / 5.0;
    X.matrix[1][1] = 1.0;
    X.matrix[1][2] = -2.0 / 5.0;

    X.matrix[2][0] = 16.0 / 15.0;
    X.matrix[2][1] = -2.0 / 3.0;
    X.matrix[2][2] = 1.0 / 5.0;

    res = s21_eq_matrix(&X, &Z);

    s21_remove_matrix(&A);
    s21_remove_matrix(&X);
    s21_remove_matrix(&Z);

    ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(s21_inverse_matrix_null_pointer) {
    // WR_MATRIX_ERROR
    matrix_t result;
    ck_assert_int_eq(s21_inverse_matrix(NULL, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_inverse_matrix_null_pointer_res) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    ck_assert_int_eq(s21_inverse_matrix(&A, NULL), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_inverse_matrix_null_pointer_matrix) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.matrix = NULL;
    matrix_t result;
    ck_assert_int_eq(s21_inverse_matrix(&A, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_inverse_matrix_normal) {
    // CALC_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t result;
    ck_assert_int_eq(s21_inverse_matrix(&A, &result), CALC_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_inverse_matrix_normal2) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    A.matrix[0][0] = 2;
    A.matrix[0][1] = 4;
    A.matrix[0][2] = -1;
    A.matrix[1][0] = 7;
    A.matrix[1][1] = 3;
    A.matrix[1][2] = 1;
    A.matrix[2][0] = -3;
    A.matrix[2][1] = 5;
    A.matrix[2][2] = 6;
    check.matrix[0][0] = -13.0 / 198.0;
    check.matrix[0][1] = 29.0 / 198.0;
    check.matrix[0][2] = -7.0 / 198.0;
    check.matrix[1][0] = 5.0 / 22.0;
    check.matrix[1][1] = -1.0 / 22.0;
    check.matrix[1][2] = 1.0 / 22.0;
    check.matrix[2][0] = -2.0 / 9.0;
    check.matrix[2][1] = 1.0 / 9.0;
    check.matrix[2][2] = 1.0 / 9.0;
    matrix_t result;
    ck_assert_int_eq(s21_inverse_matrix(&A, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);

    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_inverse_matrix_normal3) {
    // CALC_ERROR
    matrix_t A;
    s21_create_matrix(3, 4, &A);
    matrix_t result;
    ck_assert_int_eq(s21_inverse_matrix(&A, &result), CALC_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_inverse_matrix02) {
    int res;
    matrix_t A = {0};
    matrix_t Z = {0};

    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = 2;

    res = s21_inverse_matrix(&A, &Z);

    ck_assert_double_eq_tol(Z.matrix[0][0], 1.0 / A.matrix[0][0], ACCURACY_EQ);
    ck_assert_int_eq(res, OK);

    s21_remove_matrix(&A);
    s21_remove_matrix(&Z);
}
END_TEST

Suite *inverse_suite(void) {
    Suite *s = suite_create("inverse_tests");

    TCase *tc_core = tcase_create("Core");
    tcase_add_test(tc_core, test_inverse_1);
    tcase_add_test(tc_core, test_inverse_2);
    tcase_add_test(tc_core, test_inverse_3);
    tcase_add_test(tc_core, test_inverse_4);
    tcase_add_test(tc_core, test_inverse_5);

    tcase_add_test(tc_core, err1);
    tcase_add_test(tc_core, err2);
    tcase_add_test(tc_core, err4);
    tcase_add_test(tc_core, err5);
    tcase_add_test(tc_core, err7);
    tcase_add_test(tc_core, err8);
    tcase_add_test(tc_core, err9);

    tcase_add_test(tc_core, t1);
    tcase_add_test(tc_core, t2);
    tcase_add_test(tc_core, t3);

    tcase_add_test(tc_core, s21_inverse_matrix_02);
    tcase_add_test(tc_core, s21_inverse_matrix_4);
    tcase_add_test(tc_core, s21_inverse_matrix02);
    tcase_add_test(tc_core, s21_inverse_matrix_0);
    tcase_add_test(tc_core, s21_inverse_matrix_1);
    tcase_add_test(tc_core, s21_inverse_matrix_5);
    tcase_add_test(tc_core, s21_inverse_matrix_06);
    tcase_add_test(tc_core, s21_inverse_matrix_normal);
    tcase_add_test(tc_core, s21_inverse_matrix_normal3);
    tcase_add_test(tc_core, s21_inverse_matrix_normal2);

    tcase_add_test(tc_core, s21_inverse_matrix_null_pointer_matrix);
    tcase_add_test(tc_core, s21_inverse_matrix_null_pointer);
    tcase_add_test(tc_core, s21_inverse_matrix_null_pointer_res);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_inverse(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = inverse_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
