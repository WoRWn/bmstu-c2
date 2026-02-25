#include "check_matrix_op.h"
#include "defines.h"
#include "matrix_op.h"
#include <check.h>
#include <stdlib.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

START_TEST(test_free_matrix_regular_matrix)
{
    int exit_code = OK;
    mtx_t matrix;
    alloc_matrix(&matrix, 3, 3);
    for (size_t i = 0; i < matrix.rows; i++)
        for (size_t j = 0; j < matrix.cols; j++)
            matrix.inner[i][j] = 1;
    exit_code = free_matrix(&matrix);
    ck_assert_ptr_null(matrix.inner);
    ck_assert_int_eq(exit_code, OK);
}
END_TEST

START_TEST(test_free_matrix_null_ptr)
{
    int exit_code = OK;
    mtx_t matrix;
    matrix.inner = NULL;
    exit_code = free_matrix(&matrix);
    ck_assert_int_eq(exit_code, NULL_FREE_PTR);
}
END_TEST

Suite *free_matrix_suite(void)
{
    Suite *s;
    TCase *tc_neg;
    TCase *tc_pos;

    s = suite_create("free_matrix");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_free_matrix_null_ptr);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_free_matrix_regular_matrix);
    suite_add_tcase(s, tc_pos);

    return s;
}

START_TEST(test_cut_matrix_to_square_remove_cols)
{
    int exit_code = OK;
    mtx_t matrix;
    alloc_matrix(&matrix, 3, 4);
    for (size_t i = 0; i < matrix.rows; i++)
        for (size_t j = 0; j < matrix.cols; j++)
            matrix.inner[i][j] = 1;
    exit_code = cut_matrix_to_square(&matrix);
    ck_assert_int_eq(exit_code, OK);
    ck_assert_int_eq((int)matrix.cols, 3);
    ck_assert_int_eq((int)matrix.rows, 3);
    for (size_t i = 0; i < matrix.rows; i++)
        for (size_t j = 0; j < matrix.cols; j++)
            ck_assert_int_eq(matrix.inner[i][j], 1);
    free_matrix(&matrix);
}
END_TEST

START_TEST(test_cut_matrix_to_square_remove_rows)
{
    int exit_code = OK;
    mtx_t matrix;
    alloc_matrix(&matrix, 4, 3);
    for (size_t i = 0; i < matrix.rows; i++)
        for (size_t j = 0; j < matrix.cols; j++)
            matrix.inner[i][j] = 1;
    exit_code = cut_matrix_to_square(&matrix);
    ck_assert_int_eq(exit_code, OK);
    ck_assert_int_eq((int)matrix.cols, 3);
    ck_assert_int_eq((int)matrix.rows, 3);
    for (size_t i = 0; i < matrix.rows; i++)
        for (size_t j = 0; j < matrix.cols; j++)
            ck_assert_int_eq(matrix.inner[i][j], 1);
    free_matrix(&matrix);
}
END_TEST

START_TEST(test_cut_matrix_to_square_null_ptr)
{
    int exit_code = OK;
    mtx_t *matrix = NULL;
    exit_code = cut_matrix_to_square(matrix);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
}
END_TEST

Suite *cut_matrix_suite(void)
{
    Suite *s;
    TCase *tc_pos;
    TCase *tc_neg;

    s = suite_create("cut_matrix");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_cut_matrix_to_square_null_ptr);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_cut_matrix_to_square_remove_cols);
    tcase_add_test(tc_pos, test_cut_matrix_to_square_remove_rows);
    suite_add_tcase(s, tc_pos);

    return s;
}

START_TEST(test_expand_matrixes_to_squares_regular_matrixes)
{
    int exit_code = OK;
    mtx_t matrix_a;
    alloc_matrix(&matrix_a, 3, 3);
    for (size_t i = 0; i < matrix_a.rows; i++)
        for (size_t j = 0; j < matrix_a.cols; j++)
            matrix_a.inner[i][j] = 1;

    mtx_t matrix_b;
    alloc_matrix(&matrix_b, 4, 4);
    for (size_t i = 0; i < matrix_b.rows; i++)
        for (size_t j = 0; j < matrix_b.cols; j++)
            matrix_b.inner[i][j] = 1;

    mtx_t res_matrix;
    alloc_matrix(&res_matrix, 4, 4);
    for (size_t i = 0; i < res_matrix.rows; i++)
        for (size_t j = 0; j < res_matrix.cols; j++)
            res_matrix.inner[i][j] = 1;

    exit_code = expand_matrixes_to_squares(&matrix_a, &matrix_b);
    ck_assert_int_eq(exit_code, OK);
    for (size_t i = 0; i < res_matrix.rows; i++)
        for (size_t j = 0; j < res_matrix.cols; j++)
        {
            ck_assert_int_eq(matrix_a.inner[i][j], res_matrix.inner[i][j]);
            ck_assert_int_eq(matrix_b.inner[i][j], res_matrix.inner[i][j]);
        }
    free_matrix(&matrix_a);
    free_matrix(&matrix_b);
    free_matrix(&res_matrix);
}
END_TEST

Suite *expand_matrixes_suite(void)
{
    Suite *s;
    TCase *tc_pos;

    s = suite_create("expand_matrixes");

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_expand_matrixes_to_squares_regular_matrixes);
    suite_add_tcase(s, tc_pos);

    return s;
}

int check_matrix_op(void)
{
    int no_failed = 0;

    SRunner *runner;

    Suite *s1 = free_matrix_suite();
    Suite *s3 = cut_matrix_suite();
    Suite *s4 = expand_matrixes_suite();

    runner = srunner_create(s1);
    srunner_add_suite(runner, s3);
    srunner_add_suite(runner, s4);

    srunner_run_all(runner, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner);

    srunner_free(runner);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
