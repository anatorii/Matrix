#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_multn_1) {
    matrix_t mat1;
    s21_create_matrix(3, 3, &mat1);
    mat1.matrix[0][0] = 1;
    mat1.matrix[1][0] = 10;
    mat1.matrix[0][2] = 2;

    double number = 10;

    matrix_t exp;
    s21_create_matrix(3, 3, &exp);
    exp.matrix[0][0] = 10;
    exp.matrix[1][0] = 100;
    exp.matrix[0][2] = 20;

    matrix_variable(act);
    s21_mult_number(&mat1, number, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_multn_2) {
    matrix_t mat1 = {0};
    s21_create_matrix(0, 0, &mat1);

    matrix_t act = {0};
    ck_assert_int_eq(s21_mult_number(&mat1, 0, &act), WR_MATRIX_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(err1) {
    matrix_t mat1;
    double num = 21;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_mult_number(&mat1, num, NULL));
}
END_TEST

START_TEST(err3) {
    matrix_t result;
    double num = 453;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_mult_number(NULL, num, &result));
}
END_TEST

START_TEST(err5) {
    matrix_t mat1;
    double num = 3;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        s21_remove_matrix(&mat1);
        ck_assert_int_eq(WR_MATRIX_ERROR, s21_mult_number(&mat1, num, &result));
    }
}
END_TEST

START_TEST(t1) {
    /**
     *  -1  -2  -3        -3  -6   -9
     *   2   4   6  x 3 =  6   12   18
     *  -3  -6  -9        -9  -18  -27
     */
    // arrange
    int rows = 3;
    int columbs = 3;
    matrix_t mat1;
    double num = 3;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columbs; j++) {
                mat1.matrix[i][j] = pow(-1, i + 1) * (i + 1) * (j + 1);
            }
        }
        // assert
        error = s21_mult_number(&mat1, num, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result.matrix[0][0], -3);
        ck_assert_double_eq(result.matrix[0][1], -6);
        ck_assert_double_eq(result.matrix[0][2], -9);
        ck_assert_double_eq(result.matrix[1][0], 6);
        ck_assert_double_eq(result.matrix[1][1], 12);
        ck_assert_double_eq(result.matrix[1][2], 18);
        ck_assert_double_eq(result.matrix[2][0], -9);
        ck_assert_double_eq(result.matrix[2][1], -18);
        ck_assert_double_eq(result.matrix[2][2], -27);

        if (!error) s21_remove_matrix(&result);

        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t2) {
    /**
     *  -1   2  -3            -1.0001   2.0002  -3.0003
     *   2   4   6  x 1.0001 = 2.0002   4.0004   6.0006
     *  -3   6  -9            -3.0003   6.0006  -9.0009
     *   4   8   12            4.0004   8.0008   12.0012
     */
    // arrange
    int rows = 4;
    int columbs = 3;
    matrix_t mat1;
    double num = 1.0001;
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
        error = s21_mult_number(&mat1, num, &result);
        ;
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result.matrix[0][0], -1.0001);
        ck_assert_double_eq(result.matrix[0][1], 2.0002);
        ck_assert_double_eq(result.matrix[0][2], -3.0003);
        ck_assert_double_eq(result.matrix[1][0], 2.0002);
        ck_assert_double_eq(result.matrix[1][1], 4.0004);
        ck_assert_double_eq(result.matrix[1][2], 6.0006);
        ck_assert_double_eq(result.matrix[2][0], -3.0003);
        ck_assert_double_eq(result.matrix[2][1], 6.0006);
        ck_assert_double_eq(result.matrix[2][2], -9.0009);
        ck_assert_double_eq(result.matrix[3][0], 4.0004);
        ck_assert_double_eq(result.matrix[3][1], 8.0008);
        ck_assert_double_eq(result.matrix[3][2], 12.0012);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t3) {
    int rows = 7;
    int columbs = 4;
    matrix_t mat1;
    double num = 132156.1216540001;
    matrix_t res;
    matrix_t result;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        if (!s21_create_matrix(rows, columbs, &res)) {
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < columbs; j++) {
                    mat1.matrix[i][j] =
                        pow(-1, (i + 1) * (j + 1)) /
                        pow((i + 1) * (j + 1), (i + 1) * (j + 1));
                    res.matrix[i][j] =
                        pow(-1, (i + 1) * (j + 1)) /
                        pow((i + 1) * (j + 1), (i + 1) * (j + 1)) * num;
                }
            }
            // assert
            error = s21_mult_number(&mat1, num, &result);
            ;
            ck_assert_int_eq(OK, error);
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < columbs; j++) {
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
    double num = 132156.1216540001;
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
        error = s21_mult_number(&mat1, num, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq_tol(result.matrix[0][0], -16315.70403593,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][1], 111856229.250869,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][2], 675646.427495269,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][3], 10765715.1977903,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[0][4], -0.163157040359352,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][0], 130125.034175874,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][1], 163155711661705.02614079,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][2], 132156007002.749695802,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][3], -942948612.01466098,
                                ACCURACY_EQ);
        ck_assert_double_eq_tol(result.matrix[1][4], 120408981173.65229313029,
                                ACCURACY_EQ);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(s21_mult_number_0) {
    // failure with WR_MATRIX_ERROR
    matrix_t A = {0};
    matrix_t result = {0};
    double number = DBL_MAX;
    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = DBL_MAX;
    ck_assert_int_eq(s21_mult_number(&A, number, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_number_00) {
    // failure with WR_MATRIX_ERROR
    matrix_t A = {0};
    matrix_t result = {0};
    double number = INFINITY;
    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = DBL_MAX;
    ck_assert_int_eq(s21_mult_number(&A, number, &result), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_number_000) {
    // failure with WR_MATRIX_ERROR
    matrix_t A = {0};
    matrix_t result = {0};
    double number = DBL_MAX;
    s21_create_matrix(2, 2, &A);
    A.matrix[0][0] = DBL_MAX;
    A.matrix[0][1] = 10;
    A.matrix[1][0] = 1;
    A.matrix[1][1] = -3;
    ck_assert_int_eq(s21_mult_number(&A, number, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_number_4) {
    // success with uninitialized values
    matrix_t A = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    double number = 3;
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &eq_matrix);
    ck_assert_int_eq(s21_mult_number(&A, number, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_mult_number_6) {
    // success with task reference values
    matrix_t A = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    double number = 2;
    s21_create_matrix(3, 3, &A);
    A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
    A.matrix[1][0] = 0, A.matrix[1][1] = 4, A.matrix[1][2] = 2;
    A.matrix[2][0] = 2, A.matrix[2][1] = 3, A.matrix[2][2] = 4;
    s21_create_matrix(3, 3, &eq_matrix);
    eq_matrix.matrix[0][0] = 2, eq_matrix.matrix[0][1] = 4,
    eq_matrix.matrix[0][2] = 6;
    eq_matrix.matrix[1][0] = 0, eq_matrix.matrix[1][1] = 8,
    eq_matrix.matrix[1][2] = 4;
    eq_matrix.matrix[2][0] = 4, eq_matrix.matrix[2][1] = 6,
    eq_matrix.matrix[2][2] = 8;
    ck_assert_int_eq(s21_mult_number(&A, number, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST
START_TEST(s21_mult_number_06) {
    int res = 0;
    double number = 2.0;
    matrix_t A = {0};
    matrix_t Z = {0};

    s21_create_matrix(0, 0, &A);

    res = s21_mult_number(&A, number, &Z);

    s21_remove_matrix(&A);
    s21_remove_matrix(&Z);

    ck_assert_int_eq(res, WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_mult_number_null_pointer_res) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(5, 5, &A);
    ck_assert_int_eq(s21_mult_number(&A, 1, NULL), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_mult_number_normal) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t result;
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    ck_assert_int_eq(s21_mult_number(&A, 2, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_number_normal2) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
            check.matrix[i][j] = (i + j + 2) * 2;
        }
    }
    matrix_t result;
    ck_assert_int_eq(s21_mult_number(&A, 2, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_number_normal3) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
            check.matrix[i][j] = (i + j + 2) * 0;
        }
    }
    matrix_t result;
    ck_assert_int_eq(s21_mult_number(&A, 0, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_number_normal4) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
            check.matrix[i][j] = (i + j + 2) * (-1.5);
        }
    }
    matrix_t result;
    ck_assert_int_eq(s21_mult_number(&A, -1.5, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_number_one_div_by_inf) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
            check.matrix[i][j] = 0;
        }
    }
    matrix_t result;
    ck_assert_int_eq(s21_mult_number(&A, 1 / INFINITY, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_number_one_div_by_inf_neg) {
    // WR_MATRIX_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
            check.matrix[i][j] = -0.0;
        }
    }
    matrix_t result;
    ck_assert_int_eq(s21_mult_number(&A, 1 / (-INFINITY), &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

Suite *multn_suite(void) {
    Suite *s = suite_create("multn_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_multn_1);
    tcase_add_test(tc_core, test_multn_2);

    tcase_add_test(tc_core, err1);
    tcase_add_test(tc_core, err3);
    tcase_add_test(tc_core, err5);

    tcase_add_test(tc_core, t1);
    tcase_add_test(tc_core, t2);
    tcase_add_test(tc_core, t3);
    tcase_add_test(tc_core, t4);

    tcase_add_test(tc_core, s21_mult_number_0);
    tcase_add_test(tc_core, s21_mult_number_00);
    tcase_add_test(tc_core, s21_mult_number_000);
    tcase_add_test(tc_core, s21_mult_number_4);
    tcase_add_test(tc_core, s21_mult_number_6);
    tcase_add_test(tc_core, s21_mult_number_06);
    tcase_add_test(tc_core, s21_mult_number_null_pointer_res);
    tcase_add_test(tc_core, s21_mult_number_normal);
    tcase_add_test(tc_core, s21_mult_number_normal2);
    tcase_add_test(tc_core, s21_mult_number_normal3);
    tcase_add_test(tc_core, s21_mult_number_normal4);
    tcase_add_test(tc_core, s21_mult_number_one_div_by_inf);
    tcase_add_test(tc_core, s21_mult_number_one_div_by_inf_neg);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_mult_number(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = multn_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
