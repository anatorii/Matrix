#include "main_test.h"

#include <check.h>
#include <stdio.h>

#include "../s21_matrix.h"

int main(void) {
    main_s21_create_matrix();
    main_s21_remove_matrix();
    main_s21_eq_matrix();
    main_s21_sum_matrix();
    main_s21_sub_matrix();
    main_s21_mult_number();
    main_s21_mult_matrix();
    main_s21_transpose();
    main_s21_determinant();
    main_s21_complements();
    main_s21_inverse();
}
