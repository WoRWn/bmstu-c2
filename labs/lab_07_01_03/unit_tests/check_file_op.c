#include "defines.h"
#include "file_op.h"
#include <check.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

#define SIZE 5

START_TEST(test_count_nums_usual)
{
    int exit_code = OK_EXIT_CODE;
    int arr[] = { 1, 2, 3, 4, 5 };
    size_t n = SIZE;
    char filename[] = "out/unit_test.txt";
    FILE *file = NULL;
    file_open(filename, "wt", &file);
    output_arr(file, arr, arr + n);
    fclose(file);

    size_t num_cnt = 0;
    file_open(filename, "rt", &file);
    exit_code = count_nums(file, &num_cnt);

    fclose(file);
    ck_assert_int_eq(num_cnt, n);
    ck_assert_int_eq(exit_code, OK_EXIT_CODE);
}
END_TEST

START_TEST(test_count_nums_empty_file)
{
    int exit_code = OK_EXIT_CODE;
    char filename[] = "out/unit_test_empty.txt";
    FILE *file = fopen(filename, "wt");
    fclose(file);

    size_t num_cnt = 0;
    file = fopen(filename, "rt");
    exit_code = count_nums(file, &num_cnt);
    fclose(file);

    ck_assert_int_eq(exit_code, EMPTY_FILE_EXIT_CODE);
}
END_TEST

START_TEST(test_count_nums_no_file)
{
    int exit_code = OK_EXIT_CODE;
    char filename[] = "error";
    FILE *file = NULL;
    file_open(filename, "rt", &file);
    size_t num_cnt = 0;
    exit_code = count_nums(file, &num_cnt);

    ck_assert_int_eq(exit_code, INVALID_FILE_EXIT_CODE);
}
END_TEST

START_TEST(test_count_nums_invalid_data)
{
    int exit_code = OK_EXIT_CODE;
    char filename[] = "out/unit_test.txt";
    FILE *file = NULL;
    file_open(filename, "wt", &file);
    fprintf(file, "invalid symbols\n");
    fclose(file);

    size_t num_cnt = 0;
    file_open(filename, "rt", &file);
    exit_code = count_nums(file, &num_cnt);
    fclose(file);
    ck_assert_int_eq(exit_code, INVALID_DATA_EXIT_CODE);
}
END_TEST

Suite *count_nums_suite(void)
{
    Suite *s;
    TCase *tc_neg;
    TCase *tc_pos;

    s = suite_create("count_nums");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_count_nums_empty_file);
    tcase_add_test(tc_neg, test_count_nums_no_file);
    tcase_add_test(tc_neg, test_count_nums_invalid_data);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_count_nums_usual);
    suite_add_tcase(s, tc_pos);

    return s;
}

START_TEST(test_input_arr_usual)
{
    int exit_code = OK_EXIT_CODE;
    int arr[] = { 1, 2, 3, 4, 5 };
    size_t n = SIZE;
    char filename[] = "out/unit_test.txt";
    FILE *file = NULL;
    file_open(filename, "wt", &file);
    output_arr(file, arr, arr + n);

    file_close(file);
    file_open(filename, "rt", &file);
    int inp_arr[SIZE];
    exit_code = input_arr(file, inp_arr, inp_arr + n);

    ck_assert_int_eq(exit_code, OK_EXIT_CODE);
    for (size_t i = 0; i < n; i++)
        ck_assert_int_eq(arr[i], inp_arr[i]);
}
END_TEST

START_TEST(test_input_arr_empty_file)
{
    int exit_code = OK_EXIT_CODE;
    char filename[] = "out/unit_test.txt";
    FILE *file = fopen(filename, "wt");
    size_t n = 0;
    fclose(file);

    int *inp_arr = NULL;
    file = fopen(filename, "rt");
    exit_code = input_arr(file, inp_arr, inp_arr + n);
    fclose(file);
    ck_assert_int_eq(exit_code, EMPTY_FILE_EXIT_CODE);
}

START_TEST(test_input_arr_no_file)
{
    int exit_code = OK_EXIT_CODE;
    size_t n = 1;
    char filename[] = "error";
    FILE *file = fopen(filename, "rt");

    int *inp_arr = NULL;
    exit_code = input_arr(file, inp_arr, inp_arr + n);

    ck_assert_int_eq(exit_code, INVALID_FILE_EXIT_CODE);
}
END_TEST

START_TEST(test_input_arr_invalid_data)
{
    int exit_code = OK_EXIT_CODE;
    char filename[] = "out/unit_test.txt";
    FILE *file = fopen(filename, "wt");
    fprintf(file, "invalid symbols\n");

    int *inp_arr = NULL;
    exit_code = input_arr(file, inp_arr, inp_arr + 1);
    fclose(file);
    ck_assert_int_eq(exit_code, INVALID_DATA_EXIT_CODE);
}
END_TEST

Suite *input_arr_suite(void)
{
    Suite *s;
    TCase *tc_neg;
    TCase *tc_pos;

    s = suite_create("input_arr");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_input_arr_empty_file);
    tcase_add_test(tc_neg, test_input_arr_no_file);
    tcase_add_test(tc_neg, test_input_arr_invalid_data);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_input_arr_usual);
    suite_add_tcase(s, tc_pos);

    return s;
}

int check_count_nums(void)
{
    int no_failed = 0;

    Suite *s;
    SRunner *runner;
    s = count_nums_suite();
    runner = srunner_create(s);
    srunner_run_all(runner, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner);
    srunner_free(runner);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int check_input_arr(void)
{
    int no_failed = 0;

    Suite *s;
    SRunner *runner;
    s = input_arr_suite();
    runner = srunner_create(s);
    srunner_run_all(runner, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner);
    srunner_free(runner);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
