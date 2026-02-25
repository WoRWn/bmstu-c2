#include "arr.h"
#include "defines.h"
#include <check.h>
#include <stdlib.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

static int compare_int(const void *num1, const void *num2);

START_TEST(test_key_one_neg_elem_arr)
{
    int exit_code = OK_EXIT_CODE;
    int arr[] = { -1 };
    size_t n = 1;
    int *pb_dst = NULL;
    int *pe_dst = NULL;

    exit_code = key(arr, arr + n, &pb_dst, &pe_dst);

    ck_assert_int_eq(exit_code, EMPTY_OUTPUT_EXIT_CODE);
}
END_TEST

START_TEST(test_key_usual_arr)
{
    int exit_code = OK_EXIT_CODE;
    int arr[] = { 1, 2, 3, -1, 4, -2, 5 };
    size_t n = 7;
    int *pb_dst = NULL;
    int *pe_dst = NULL;

    exit_code = key(arr, arr + n, &pb_dst, &pe_dst);
    ck_assert_int_eq(exit_code, OK_EXIT_CODE);

    int *p_cur_arr = arr;
    int *p_cur_target = pb_dst;
    ck_assert_int_eq(pe_dst - pb_dst, 5);
    while (p_cur_target < pe_dst)
    {
        ck_assert_int_eq(*p_cur_arr, *p_cur_target);
        p_cur_arr++;
        p_cur_target++;
    }
    free(pb_dst);
}
END_TEST

START_TEST(test_key_only_positive_arr)
{
    int exit_code = OK_EXIT_CODE;
    int arr[] = { 1, 2, 3, 4, 5 };
    size_t n = 5;
    int *pb_dst = NULL;
    int *pe_dst = NULL;

    exit_code = key(arr, arr + n, &pb_dst, &pe_dst);
    ck_assert_int_eq(exit_code, OK_EXIT_CODE);

    int *p_cur_arr = arr;
    int *p_cur_target = pb_dst;
    ck_assert_int_eq(pe_dst - pb_dst, n);
    while (p_cur_target < pe_dst)
    {
        ck_assert_int_eq(*p_cur_arr, *p_cur_target);
        p_cur_arr++;
        p_cur_target++;
    }
    free(pb_dst);
}
END_TEST

Suite *key_suite(void)
{
    Suite *s;
    TCase *tc_neg;
    TCase *tc_pos;

    s = suite_create("key");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_key_one_neg_elem_arr);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_key_usual_arr);
    tcase_add_test(tc_pos, test_key_only_positive_arr);
    suite_add_tcase(s, tc_pos);

    return s;
}

START_TEST(test_mysort_usual)
{
    int arr[] = { 5, 4, 3, 2, 1 };
    size_t n = 5;

    mysort(arr, n, sizeof(int), compare_int);

    int sorted_arr[] = { 1, 2, 3, 4, 5 };
    for (size_t i = 0; i < n; i++)
        ck_assert_int_eq(arr[i], sorted_arr[i]);
}
END_TEST

Suite *mysort_suite(void)
{
    Suite *s;
    TCase *tc_pos;

    s = suite_create("mysort");

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_mysort_usual);
    suite_add_tcase(s, tc_pos);

    return s;
}

int check_key(void)
{
    int no_failed = 0;

    Suite *s;
    SRunner *runner;
    s = key_suite();
    runner = srunner_create(s);
    srunner_run_all(runner, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner);
    srunner_free(runner);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int check_mysort(void)
{
    int no_failed = 0;

    Suite *s;
    SRunner *runner;
    s = mysort_suite();
    runner = srunner_create(s);
    srunner_run_all(runner, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner);
    srunner_free(runner);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int compare_int(const void *num1, const void *num2)
{
    return *(int *)num1 - *(int *)num2;
}
