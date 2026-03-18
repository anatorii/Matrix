#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_complements_1) {
    matrix_t mat1 = {0};
    s21_create_matrix(3, 3, &mat1);
    mat1.matrix[0][0] = 1;
    mat1.matrix[0][1] = 2;
    mat1.matrix[0][2] = 3;
    mat1.matrix[1][0] = 0;
    mat1.matrix[1][1] = 4;
    mat1.matrix[1][2] = 2;
    mat1.matrix[2][0] = 5;
    mat1.matrix[2][1] = 2;
    mat1.matrix[2][2] = 1;

    matrix_t exp = {0};
    s21_create_matrix(3, 3, &exp);
    exp.matrix[0][0] = 0;
    exp.matrix[0][1] = 10;
    exp.matrix[0][2] = -20;
    exp.matrix[1][0] = 4;
    exp.matrix[1][1] = -14;
    exp.matrix[1][2] = 8;
    exp.matrix[2][0] = -8;
    exp.matrix[2][1] = -2;
    exp.matrix[2][2] = 4;

    matrix_t act = {0};
    s21_calc_complements(&mat1, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_complements_2) {
    matrix_t mat1 = {0};
    s21_create_matrix(1, 1, &mat1);
    mat1.matrix[0][0] = 1;

    matrix_t exp = {0};
    s21_create_matrix(1, 1, &exp);
    exp.matrix[0][0] = 1;

    matrix_t act = {0};
    s21_calc_complements(&mat1, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_complements_3) {
    matrix_t mat1 = {0};
    s21_create_matrix(0, 0, &mat1);

    matrix_t act = {0};
    ck_assert_int_eq(s21_calc_complements(&mat1, &act), WR_MATRIX_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_complements_4) {
    matrix_t mat1 = {0};
    s21_create_matrix(3, 4, &mat1);

    matrix_t act = {0};
    ck_assert_int_eq(s21_calc_complements(&mat1, &act), CALC_ERROR);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(test_complements_5) {
    matrix_t mat1 = {0};
    s21_create_matrix(1, 1, &mat1);
    mat1.matrix[0][0] = 7;

    matrix_t exp = {0};
    s21_create_matrix(1, 1, &exp);
    exp.matrix[0][0] = 1;

    matrix_t act = {0};
    s21_calc_complements(&mat1, &act);

    ck_assert_int_eq(s21_eq_matrix(&act, &exp), SUCCESS);

    s21_remove_matrix(&mat1);
    s21_remove_matrix(&exp);
    s21_remove_matrix(&act);
}
END_TEST

START_TEST(err1) {
    matrix_t mat1;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_calc_complements(&mat1, NULL));
}
END_TEST

START_TEST(err2) {
    matrix_t result;
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_calc_complements(NULL, &result));
}
END_TEST

START_TEST(err4) {
    ck_assert_int_eq(WR_MATRIX_ERROR, s21_calc_complements(NULL, NULL));
}
END_TEST

START_TEST(err5) {
    matrix_t mat1;
    matrix_t result;
    if (!s21_create_matrix(3, 3, &mat1)) {
        s21_remove_matrix(&mat1);
        ck_assert_int_eq(WR_MATRIX_ERROR, s21_calc_complements(&mat1, &result));
    }
}
END_TEST

START_TEST(err7) {
    // 3x5
    matrix_t mat1;
    matrix_t result;
    if (!s21_create_matrix(3, 5, &mat1)) {
        ck_assert_int_eq(CALC_ERROR, s21_calc_complements(&mat1, &result));
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(err8) {
    // 7x3
    matrix_t mat1;
    matrix_t result;
    if (!s21_create_matrix(7, 3, &mat1)) {
        ck_assert_int_eq(CALC_ERROR, s21_calc_complements(&mat1, &result));
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t1) {
    /**
     *  -3  -6   -9          0  0  0
     *   6   12   18    M =  0  0  0
     *  -9  -18  -27         0  0  0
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
        error = s21_calc_complements(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result.matrix[0][0], 0);
        ck_assert_double_eq(result.matrix[0][1], 0);
        ck_assert_double_eq(result.matrix[0][2], 0);
        ck_assert_double_eq(result.matrix[1][0], 0);
        ck_assert_double_eq(result.matrix[1][1], 0);
        ck_assert_double_eq(result.matrix[1][2], 0);
        ck_assert_double_eq(result.matrix[2][0], 0);
        ck_assert_double_eq(result.matrix[2][1], 0);
        ck_assert_double_eq(result.matrix[2][2], 0);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t2) {
    /**
     *  -1   2  -3          -1  -2  -3    0  4  0
     *   2   4   6    М =    2   4   6  = 0  0  0
     *  -3   6  -9          -3  -6  -9    0  12 0
     *   4   8   12          4   8   12   0  0  0
     */
    // arrange
    int rows = 4;
    int columbs = 4;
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
        error = s21_calc_complements(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result.matrix[0][0], 0);
        ck_assert_double_eq(result.matrix[0][1], 0);
        ck_assert_double_eq(result.matrix[0][2], 0);
        ck_assert_double_eq(result.matrix[0][3], 0);
        ck_assert_double_eq(result.matrix[1][0], 0);
        ck_assert_double_eq(result.matrix[1][1], 0);
        ck_assert_double_eq(result.matrix[1][2], 0);
        ck_assert_double_eq(result.matrix[1][3], 0);
        ck_assert_double_eq(result.matrix[2][0], 0);
        ck_assert_double_eq(result.matrix[2][1], 0);
        ck_assert_double_eq(result.matrix[2][2], 0);
        ck_assert_double_eq(result.matrix[2][3], 0);
        ck_assert_double_eq(result.matrix[3][0], 0);
        ck_assert_double_eq(result.matrix[3][1], 0);
        ck_assert_double_eq(result.matrix[3][2], 0);
        ck_assert_double_eq(result.matrix[3][3], 0);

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
        error = s21_calc_complements(&mat1, &result);
        ck_assert_int_eq(OK, error);
        ck_assert_double_eq(result.matrix[0][0], 6);
        ck_assert_double_eq(result.matrix[0][1], -5);
        ck_assert_double_eq(result.matrix[1][0], -44);
        ck_assert_double_eq(result.matrix[1][1], 8);

        if (!error) s21_remove_matrix(&result);
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(t4) {
    int rows = 5;
    int columbs = 5;
    matrix_t mat1;
    matrix_t result;
    matrix_t res;
    int error = 4;
    if (!s21_create_matrix(rows, columbs, &mat1)) {
        if (!s21_create_matrix(rows, columbs, &res)) {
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

            res.matrix[0][0] = -5.203296562853859e+21;
            res.matrix[0][1] = 1.5083720799772544e+21;
            res.matrix[0][2] = 4.64169698221028540416e+20;
            res.matrix[0][3] = -4.51850129895310462287872e+23;
            res.matrix[0][4] = -2.047911470933746246483968e+24;
            res.matrix[1][0] = 68669878018766720;
            res.matrix[1][1] = -19142343757428116;
            res.matrix[1][2] = -5890902965069325;
            res.matrix[1][3] = 199363329626026912;
            res.matrix[1][4] = -1.3049034387665002496e+19;
            res.matrix[2][0] = -3.75363792283625455616e+20;
            res.matrix[2][1] = 1785447279231121.25;
            res.matrix[2][2] = 549431368131906.25;
            res.matrix[2][3] = -587458375179320832;
            res.matrix[2][4] = -2424101824642003968;
            res.matrix[3][0] = 1.8988636934444957696e+19;
            res.matrix[3][1] = -22634369763781348;
            res.matrix[3][2] = 1.4471015053374261248e+19;
            res.matrix[3][3] = -644237642396910464;
            res.matrix[3][4] = 1.4781996898043975680e+19;
            res.matrix[4][0] = 1.04687329756187721728e+20;
            res.matrix[4][1] = 1.7261834435445645312e+19;
            res.matrix[4][2] = -9165789302952707072;
            res.matrix[4][3] = -1.78617640269851197440e+20;
            res.matrix[4][4] = -2.3381345653980288516096e+22;

            // assert
            error = s21_calc_complements(&mat1, &result);
            ck_assert_int_eq(OK, error);

            ck_assert_double_eq(result.matrix[0][0], res.matrix[0][0]);
            ck_assert_double_eq(result.matrix[0][1], res.matrix[0][1]);
            ck_assert_double_eq(result.matrix[0][2], res.matrix[0][2]);
            ck_assert_double_eq(result.matrix[0][3], res.matrix[0][3]);
            ck_assert_double_eq(result.matrix[0][4], res.matrix[0][4]);
            ck_assert_double_eq(result.matrix[1][0], res.matrix[1][0]);
            ck_assert_double_eq(result.matrix[1][1], res.matrix[1][1]);
            ck_assert_double_eq(result.matrix[1][2], res.matrix[1][2]);
            ck_assert_double_eq(result.matrix[1][3], res.matrix[1][3]);
            ck_assert_double_eq(result.matrix[1][4], res.matrix[1][4]);
            ck_assert_double_eq(result.matrix[2][0], res.matrix[2][0]);
            ck_assert_double_eq(result.matrix[2][1], res.matrix[2][1]);
            ck_assert_double_eq(result.matrix[2][2], res.matrix[2][2]);
            ck_assert_double_eq(result.matrix[2][3], res.matrix[2][3]);
            ck_assert_double_eq(result.matrix[2][4], res.matrix[2][4]);
            ck_assert_double_eq(result.matrix[3][0], res.matrix[3][0]);
            ck_assert_double_eq(result.matrix[3][1], res.matrix[3][1]);
            ck_assert_double_eq(result.matrix[3][2], res.matrix[3][2]);
            ck_assert_double_eq(result.matrix[3][3], res.matrix[3][3]);
            ck_assert_double_eq(result.matrix[3][4], res.matrix[3][4]);
            ck_assert_double_eq(result.matrix[4][0], res.matrix[4][0]);
            ck_assert_double_eq(result.matrix[4][1], res.matrix[4][1]);
            ck_assert_double_eq(result.matrix[4][2], res.matrix[4][2]);
            ck_assert_double_eq(result.matrix[4][3], res.matrix[4][3]);
            ck_assert_double_eq(result.matrix[4][4], res.matrix[4][4]);

            if (!error) s21_remove_matrix(&result);
            s21_remove_matrix(&res);
        }
        s21_remove_matrix(&mat1);
    }
}
END_TEST

START_TEST(s21_calc_complements_null_pointer) {
    // WR_MATRIX_ERROR
    matrix_t result;
    ck_assert_int_eq(s21_calc_complements(NULL, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_calc_complements_null_pointer_matrix) {
    // WR_MATRIX_ERROR
    matrix_t A;
    A.matrix = NULL;
    matrix_t result;
    ck_assert_int_eq(s21_calc_complements(&A, &result), WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_calc_complements_normal) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);
    matrix_t result;
    matrix_t check;
    s21_create_matrix(3, 3, &check);
    ck_assert_int_eq(s21_calc_complements(&A, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_calc_complements_normal2) {
    // OK
    matrix_t A;
    s21_create_matrix(3, 3, &A);

    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.columns; ++j) {
            A.matrix[i][j] = i + j + 2;
        }
    }

    matrix_t check;
    s21_create_matrix(3, 3, &check);
    check.matrix[0][0] = -1;
    check.matrix[0][1] = 2;
    check.matrix[0][2] = -1;
    check.matrix[1][0] = 2;
    check.matrix[1][1] = -4;
    check.matrix[1][2] = 2;
    check.matrix[2][0] = -1;
    check.matrix[2][1] = 2;
    check.matrix[2][2] = -1;
    matrix_t result;

    ck_assert_int_eq(s21_calc_complements(&A, &result), OK);

    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_calc_complements_normal3) {
    // CALC_ERROR
    matrix_t A;
    s21_create_matrix(3, 4, &A);
    matrix_t result;
    ck_assert_int_eq(s21_calc_complements(&A, &result), CALC_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

// START_TEST(s21_calc_complements_inf) {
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

//     ck_assert_int_eq(s21_calc_complements(&A, &result), WR_MATRIX_ERROR);

//     s21_remove_matrix(&A);
//     s21_remove_matrix(&result);
// }
// END_TEST

// START_TEST(s21_calc_complements_inf_neg) {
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
//     ck_assert_int_eq(s21_calc_complements(&A, &result), WR_MATRIX_ERROR);
//     s21_remove_matrix(&A);
//     s21_remove_matrix(&result);
// }
// END_TEST

START_TEST(s21_calc_complements_0) {
    // OK
    matrix_t A = {0};
    matrix_t result = {0};
    matrix_t check = {0};
    s21_create_matrix(1, 1, &A);
    s21_create_matrix(1, 1, &check);
    A.matrix[0][0] = 10.0;
    check.matrix[0][0] = 1.0;
    ck_assert_int_eq(s21_calc_complements(&A, &result), OK);
    ck_assert_int_eq(s21_eq_matrix(&check, &result), SUCCESS);

    s21_remove_matrix(&A);
    s21_remove_matrix(&check);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_calc_complements_1) {
    // failure with WR_MATRIX_ERROR
    matrix_t A = {0};
    s21_create_matrix(3, 3, &A);
    ck_assert_int_eq(s21_calc_complements(&A, NULL), WR_MATRIX_ERROR);
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(s21_calc_complements_01) {
    int res = 0;
    matrix_t A = {0};
    matrix_t Z = {0};
    matrix_t X = {0};

    s21_create_matrix(4, 4, &A);
    A.matrix[0][0] = 112.0;
    A.matrix[0][1] = 243.0;
    A.matrix[0][2] = 3.0;
    A.matrix[0][3] = -8.0;
    A.matrix[1][0] = 47.0;
    A.matrix[1][1] = 51.0;
    A.matrix[1][2] = -66.0;
    A.matrix[1][3] = 99.0;
    A.matrix[2][0] = -74.0;
    A.matrix[2][1] = 85.0;
    A.matrix[2][2] = 97.0;
    A.matrix[2][3] = 63.0;
    A.matrix[3][0] = -13.0;
    A.matrix[3][1] = 79.0;
    A.matrix[3][2] = -99.0;
    A.matrix[3][3] = -121.0;

    s21_calc_complements(&A, &Z);

    s21_create_matrix(4, 4, &X);

    X.matrix[0][0] = -2879514.0;
    X.matrix[0][1] = -1236631.0;
    X.matrix[0][2] = -1685096.0;
    X.matrix[0][3] = 880697.0;
    X.matrix[1][0] = 1162090.0;
    X.matrix[1][1] = -714015.0;
    X.matrix[1][2] = 4046255.0;
    X.matrix[1][3] = -3901600.0;
    X.matrix[2][0] = 4362897.0;
    X.matrix[2][1] = -2049432.0;
    X.matrix[2][2] = -532912.0;
    X.matrix[2][3] = -1370781.0;
    X.matrix[3][0] = 3412773.0;
    X.matrix[3][1] = -1569493.0;
    X.matrix[3][2] = 3144517.0;
    X.matrix[3][3] = 1284666.0;

    res = s21_eq_matrix(&X, &Z);

    s21_remove_matrix(&A);
    s21_remove_matrix(&X);
    s21_remove_matrix(&Z);

    ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(s21_calc_complements_2) {
    // failure with vector matrix (rows or cols == 1)
    matrix_t A = {0};
    matrix_t result = {0};
    s21_create_matrix(1, 3, &A);
    A.matrix[0][0] = 1;
    A.matrix[0][1] = 4;
    A.matrix[0][2] = 7;
    ck_assert_int_eq(s21_calc_complements(&A, &result), CALC_ERROR);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_calc_complements_3) {
    // success with task reference values
    matrix_t A = {0};
    matrix_t result = {0};
    matrix_t eq_matrix = {0};
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &eq_matrix);
    A.matrix[0][0] = 1, A.matrix[0][1] = 2, A.matrix[0][2] = 3;
    A.matrix[1][0] = 0, A.matrix[1][1] = 4, A.matrix[1][2] = 2;
    A.matrix[2][0] = 5, A.matrix[2][1] = 2, A.matrix[2][2] = 1;
    ck_assert_int_eq(s21_calc_complements(&A, &result), OK);
    eq_matrix.matrix[0][0] = 0, eq_matrix.matrix[0][1] = 10,
    eq_matrix.matrix[0][2] = -20;
    eq_matrix.matrix[1][0] = 4, eq_matrix.matrix[1][1] = -14,
    eq_matrix.matrix[1][2] = 8;
    eq_matrix.matrix[2][0] = -8, eq_matrix.matrix[2][1] = -2,
    eq_matrix.matrix[2][2] = 4;
    ck_assert_int_eq(s21_eq_matrix(&result, &eq_matrix), SUCCESS);
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
    s21_remove_matrix(&eq_matrix);
}
END_TEST

START_TEST(s21_calc_complements_03) {
    int res = 0;
    matrix_t A = {0};
    matrix_t Z = {0};

    s21_create_matrix(4, 3, &A);
    A.matrix[0][0] = -1.0;
    A.matrix[0][1] = 2.0;
    A.matrix[0][2] = 7.0;
    A.matrix[1][0] = 1.0;
    A.matrix[1][1] = 0.0;
    A.matrix[1][2] = 0.0;
    A.matrix[2][0] = 47.0;
    A.matrix[2][1] = 13.0;
    A.matrix[2][2] = 17.0;
    A.matrix[3][0] = 22.0;
    A.matrix[3][1] = 7.0;
    A.matrix[3][2] = 1.0;

    res = s21_calc_complements(&A, &Z);

    s21_remove_matrix(&A);

    ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

START_TEST(s21_calc_complements_04) {
    int res = 0;
    matrix_t A = {0};
    matrix_t Z = {0};

    s21_create_matrix(2, 2, &A);
    s21_remove_matrix(&A);

    res = s21_calc_complements(&A, &Z);

    ck_assert_int_eq(res, WR_MATRIX_ERROR);
}
END_TEST

START_TEST(s21_calc_complements_05) {
    int res = 0;
    matrix_t A = {0};
    matrix_t Z = {0};
    matrix_t X = {0};

    s21_create_matrix(1, 1, &A);
    s21_create_matrix(1, 1, &X);

    A.matrix[0][0] = 5.0;
    X.matrix[0][0] = 1.0;

    s21_calc_complements(&A, &Z);

    res = s21_eq_matrix(&X, &Z);

    s21_remove_matrix(&A);
    s21_remove_matrix(&X);
    s21_remove_matrix(&Z);

    ck_assert_int_eq(res, 1);
}
END_TEST

Suite *complements_suite(void) {
    Suite *s = suite_create("complements_tests");

    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_complements_1);
    tcase_add_test(tc_core, test_complements_2);
    tcase_add_test(tc_core, test_complements_3);
    tcase_add_test(tc_core, test_complements_4);
    tcase_add_test(tc_core, test_complements_5);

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

    tcase_add_test(tc_core, s21_calc_complements_null_pointer);
    tcase_add_test(tc_core, s21_calc_complements_null_pointer_matrix);
    // tcase_add_test(tc_core, s21_calc_complements_inf);
    // tcase_add_test(tc_core, s21_calc_complements_inf_neg);
    tcase_add_test(tc_core, s21_calc_complements_normal);
    tcase_add_test(tc_core, s21_calc_complements_normal2);
    tcase_add_test(tc_core, s21_calc_complements_normal2);
    tcase_add_test(tc_core, s21_calc_complements_normal3);
    tcase_add_test(tc_core, s21_calc_complements_0);
    tcase_add_test(tc_core, s21_calc_complements_1);
    tcase_add_test(tc_core, s21_calc_complements_01);
    tcase_add_test(tc_core, s21_calc_complements_2);
    tcase_add_test(tc_core, s21_calc_complements_3);
    tcase_add_test(tc_core, s21_calc_complements_03);
    tcase_add_test(tc_core, s21_calc_complements_04);
    tcase_add_test(tc_core, s21_calc_complements_05);

    suite_add_tcase(s, tc_core);
    return s;
}

// Запуск тестов
int main_s21_complements(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = complements_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
