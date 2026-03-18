#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_sub_1) {
    matrix_t mat1 = {0};
    s21_create_matrix(3, 3, &mat1);
    mat1.matrix[0][0] = 2;
    mat1.matrix[1][0] = 120;
    mat1.matrix[0][2] = 23;

    matrix_t mat2 = {0};
    s21_create_matrix(3, 3, &mat2);
    mat2.matrix[0][0] = 1;
    mat2.matrix[1][0] = 10;
    mat2.matrix[0][2] = 2;

    matrix_t exp = {0};
    s21_create_matrix(3, 3, &exp);
    exp.matrix[0][0] = 1;
    exp.matrix[1][0] = 110;
    exp.matrix[0][2] = 21;

    matrix_t act = {0};
    s21_sub_matrix(&mat1, &mat2, &act);
    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_sub_2) {
    matrix_t mat1 = {0};
    s21_create_matrix(0, 0, &mat1);

    matrix_t mat2 = {0};
    s21_create_matrix(0, 0, &mat2);

    matrix_t act = {0};
    ck_assert_int_eq(s21_sub_matrix(&mat1, &mat2, &act), WR_MATRIX_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_sub_3) {
    matrix_t mat1 = {0};
    s21_create_matrix(2, 3, &mat1);

    matrix_t mat2 = {0};
    s21_create_matrix(5, 7, &mat2);

    matrix_t act = {0};
    ck_assert_int_eq(s21_sub_matrix(&mat1, &mat2, &act), CALC_ERROR);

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
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_sub_matrix(&mat1, &mat2, NULL));
    s21_remove_matrix(&mat1);
    s21_remove_matrix(&mat2);
}
END_TEST

START_TEST(err2) {
    matrix_t mat1;
    matrix_t result;
    s21_create_matrix(1, 1, &mat1);
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_sub_matrix(&mat1, NULL, &result));
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(err3) {
    matrix_t mat1;
    matrix_t result;
    s21_create_matrix(1, 1, &mat1);
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_sub_matrix(NULL, &mat1, &result));
    s21_remove_matrix(&mat1);
}
END_TEST

START_TEST(err4) {
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_sub_matrix(NULL, NULL, NULL));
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
                             s21_sub_matrix(&mat1, &mat2, &result));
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
                             s21_sub_matrix(&mat2, &mat1, &result));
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
            ck_assert_int_eq(CALC_ERROR, s21_sub_matrix(&mat2, &mat1, &result));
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
            ck_assert_int_eq(CALC_ERROR, s21_sub_matrix(&mat2, &mat1, &result));
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t1) {
    /**
     *  -3  -6   -9     -1  -2  -3    -2  -4  -6
     *   6   12   18  -  2   4   6 =   4   8   12
     *  -9  -18  -27    -3  -6  -9    -6  -12 -18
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
            error = s21_sub_matrix(&mat1, &mat2, &result);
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
     *  -1   2  -3      -1  -2  -3    0  4  0
     *   2   4   6  -    2   4   6  = 0  0  0
     *  -3   6  -9      -3  -6  -9    0  12 0
     *   4   8   12      4   8   12   0  0  0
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
            error = s21_sub_matrix(&mat1, &mat2, &result);
            ck_assert_int_eq(OK, error);
            ck_assert_double_eq(result.matrix[0][0], 0);
            ck_assert_double_eq(result.matrix[0][1], 4);
            ck_assert_double_eq(result.matrix[0][2], 0);
            ck_assert_double_eq(result.matrix[1][0], 0);
            ck_assert_double_eq(result.matrix[1][1], 0);
            ck_assert_double_eq(result.matrix[1][2], 0);
            ck_assert_double_eq(result.matrix[2][0], 0);
            ck_assert_double_eq(result.matrix[2][1], 12);
            ck_assert_double_eq(result.matrix[2][2], 0);
            ck_assert_double_eq(result.matrix[3][0], 0);
            ck_assert_double_eq(result.matrix[3][1], 0);
            ck_assert_double_eq(result.matrix[3][2], 0);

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
                                pow((i + 1) * (j + 1), (i + 1) * (j + 1)) -
                            pow(-1, (i + 1) * (j + 1)) /
                                pow((i + 1) * (j + 1), (i + 1) * (j + 1) * 2);
                    }
                }
                // assert
                error = s21_sub_matrix(&mat1, &mat2, &result);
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
            error = s21_sub_matrix(&mat2, &mat1, &result);
            ck_assert_int_eq(OK, error);

            ck_assert_double_eq_tol(result.matrix[0][0], 94654.2466046,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][1], 35.3830884532,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][2], -124873.1124868,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][3], -3562.9242,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[0][4], 500.000001234578,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][0], 0.0153688500000001,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][1], -1234575892,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][2], -3456545.132456,
                                    ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][3], 0, ACCURACY_EQ);
            ck_assert_double_eq_tol(result.matrix[1][4], -910100, ACCURACY_EQ);

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&mat2);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(s21_sub_matrix_1) {
    // failure error with wrong matrices
    matrix_t A;
    matrix_t B;
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &B);
    ck_assert_int_eq(s21_sub_matrix(&A, &B, NULL), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_sub_matrix_2) {
    // failure with different dimensions of matrices
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    s21_create_matrix(4, 4, &A);
    s21_create_matrix(5, 5, &B);
    ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_sub_normal) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t B;
    s21_create_matrix(3, 3, &B);
    matrix_t result;
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_sub_normal2) {
    // CALC_ERROR
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t B;
    s21_create_matrix(3, 4, &B);
    matrix_t result;
    ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(s21_sub_normal3) {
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
            B.matrix[i][j] = i + j + 4;
            check.matrix[i][j] = -2;
        }
    }
    matrix_t result;
    ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_sub_normal4) {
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
            B.matrix[i][j] = i + j + 4;
            check.matrix[i][j] = -2;
        }
    }
    B.matrix[0][2] = -1;
    check.matrix[0][2] = 5;
    matrix_t result;
    ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_sub_matrix_5) {
    // sucess with uninitialized values
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(5, 5, &A);
    s21_create_matrix(5, 5, &B);
    s21_create_matrix(5, 5, &eq_matrix);
    ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_sub_matrix_6) {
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
    ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), OK);
    eq_matrix.matrix[0][0] = 0, eq_matrix.matrix[0][1] = 2,
    eq_matrix.matrix[0][2] = 3;
    eq_matrix.matrix[1][0] = -2, eq_matrix.matrix[1][1] = 4,
    eq_matrix.matrix[1][2] = 5;
    eq_matrix.matrix[2][0] = -3, eq_matrix.matrix[2][1] = -4,
    eq_matrix.matrix[2][2] = 5;
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_sub_matrix_08) {
    int res = 0;
    matrix_t A = {0};
    matrix_t B = {0};
    matrix_t Z = {0};

    s21_create_matrix(4, 2, &A);

    s21_create_matrix(4, 3, &B);

    res = s21_sub_matrix(&A, &B, &Z);

    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&Z);

    ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

Suite *sub_suite(void) {
    Suite *s = suite_create("sub_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_sub_1);
    tcase_add_test(tc_core, test_sub_2);
    tcase_add_test(tc_core, test_sub_3);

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

    tcase_add_test(tc_core, s21_sub_matrix_1);
    tcase_add_test(tc_core, s21_sub_matrix_2);
    tcase_add_test(tc_core, s21_sub_matrix_5);
    tcase_add_test(tc_core, s21_sub_matrix_6);
    tcase_add_test(tc_core, s21_sub_matrix_08);
    tcase_add_test(tc_core, s21_sub_normal);
    tcase_add_test(tc_core, s21_sub_normal2);
    tcase_add_test(tc_core, s21_sub_normal3);
    tcase_add_test(tc_core, s21_sub_normal4);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_sub_matrix(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = sub_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
