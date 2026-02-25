#include "arr.h"
#include "defines.h"
#include <check.h>
#include <stdlib.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

static int compare_int(const void *num1, const void *num2);

START_TEST(test_key_basic)
{
    int arr[] = {1, 2, 3};
    int *pb_dst = malloc(3 * sizeof(int));
    int *pe_dst = pb_dst + 3;
    
    int exit_code = key(arr, arr + 3, &pb_dst, &pe_dst);
    ck_assert_int_eq(exit_code, OK);
    ck_assert_int_eq(pb_dst[0], 1);
    ck_assert_int_eq(pb_dst[1], 2);
    ck_assert_int_eq(pb_dst[2], 3);
    
    free(pb_dst);
}
END_TEST

START_TEST(test_key_null_args)
{
    int exit_code = key(NULL, NULL, NULL, NULL);
    ck_assert_int_eq(exit_code, NULL_PTR_ARG);
}
END_TEST

START_TEST(test_mysort_basic)
{
    int arr[] = {3, 1, 2};
    mysort(arr, 3, sizeof(int), compare_int);
    ck_assert_int_eq(arr[0], 1);
    ck_assert_int_eq(arr[1], 2);
    ck_assert_int_eq(arr[2], 3);
}
END_TEST

START_TEST(test_count_nums_basic)
{
    FILE *tmp = tmpfile();
    fprintf(tmp, "10 20 30");
    rewind(tmp);
    
    size_t count = 0;
    int exit_code = count_nums(tmp, &count);
    fclose(tmp);
    
    ck_assert_int_eq(exit_code, OK);
    ck_assert_int_eq(count, 3);
}
END_TEST

START_TEST(test_count_nums_empty)
{
    FILE *tmp = tmpfile();
    size_t count = 0;
    int exit_code = count_nums(tmp, &count);
    fclose(tmp);
    
    ck_assert_int_eq(exit_code, EMPTY_FILE);
}
END_TEST

START_TEST(test_input_arr_basic)
{
    FILE *tmp = tmpfile();
    fprintf(tmp, "10 20 30");
    rewind(tmp);
    
    int arr[3];
    int exit_code = input_arr(tmp, arr, arr + 3);
    fclose(tmp);
    
    ck_assert_int_eq(exit_code, OK);
    ck_assert_int_eq(arr[0], 10);
    ck_assert_int_eq(arr[1], 20);
    ck_assert_int_eq(arr[2], 30);
}
END_TEST

START_TEST(test_output_arr_basic)
{
    FILE *tmp = tmpfile();
    int arr[] = {10, 20, 30};
    
    int exit_code = output_arr(tmp, arr, arr + 3);
    rewind(tmp);
    
    int a, b, c;
    fscanf(tmp, "%d %d %d", &a, &b, &c);
    fclose(tmp);
    
    ck_assert_int_eq(exit_code, OK);
    ck_assert_int_eq(a, 10);
    ck_assert_int_eq(b, 20);
    ck_assert_int_eq(c, 30);
}
END_TEST

START_TEST(test_filter_arr_basic)
{
    int arr[] = {1, -2, 3, -4, 5};
    int *pb_dst = NULL;
    int *pe_dst = NULL;
    
    int exit_code = filter_arr(arr, arr + 5, &pb_dst, &pe_dst);
    ck_assert_int_eq(exit_code, OK);
    ck_assert_int_eq(pe_dst - pb_dst, 3);
    ck_assert_int_eq(pb_dst[0], 1);
    ck_assert_int_eq(pb_dst[1], -2);
    ck_assert_int_eq(pb_dst[2], 3);
    
    free(pb_dst);
}
END_TEST

Suite *arr_suite(void)
{
    Suite *s = suite_create("arr");
    TCase *tc = tcase_create("all_tests");
    
    tcase_add_test(tc, test_key_basic);
    tcase_add_test(tc, test_key_null_args);
    tcase_add_test(tc, test_mysort_basic);
    tcase_add_test(tc, test_count_nums_basic);
    tcase_add_test(tc, test_count_nums_empty);
    tcase_add_test(tc, test_input_arr_basic);
    tcase_add_test(tc, test_output_arr_basic);
    tcase_add_test(tc, test_filter_arr_basic);
    
    suite_add_tcase(s, tc);
    return s;
}

int check_all(void)
{
    int no_failed = 0;
    Suite *s = arr_suite();
    SRunner *runner = srunner_create(s);
    srunner_run_all(runner, CK_NORMAL);
    no_failed = srunner_ntests_failed(runner);
    srunner_free(runner);
    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int compare_int(const void *num1, const void *num2)
{
    return *(int *)num1 - *(int *)num2;
}
