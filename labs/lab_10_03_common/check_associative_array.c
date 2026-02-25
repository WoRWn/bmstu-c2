#include "associative_array.h"
#include <check.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

static void sum_values_callback(const char *key, int *num, void *param)
{
    (void)key;
    if (param) {
        int *sum = (int *)param;
        *sum += *num;
    }
}

static void increment_values_callback(const char *key, int *num, void *param)
{
    (void)key;
    (void)param;
    (*num)++;
}

START_TEST(test_assoc_array_create_destroy)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_ptr_nonnull(arr);
    assoc_array_destroy(&arr);
    ck_assert_ptr_null(arr);
}
END_TEST

START_TEST(test_assoc_array_insert_null_params)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(NULL, "key", 10), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_insert(arr, NULL, 10), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_insert(arr, "", 10), ASSOC_ARRAY_INVALID_PARAM);
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_find_null_params)
{
    assoc_array_t arr = assoc_array_create();
    int *num;
    ck_assert_int_eq(assoc_array_find(NULL, "key", &num), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_find(arr, NULL, &num), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_find(arr, "key", NULL), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_find(arr, "", &num), ASSOC_ARRAY_INVALID_PARAM);
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_remove_null_params)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_remove(NULL, "key"), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_remove(arr, NULL), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_remove(arr, ""), ASSOC_ARRAY_INVALID_PARAM);
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_clear_null_params)
{
    ck_assert_int_eq(assoc_array_clear(NULL), ASSOC_ARRAY_INVALID_PARAM);
}
END_TEST

START_TEST(test_assoc_array_each_null_params)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_each(NULL, sum_values_callback, NULL), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_each(arr, NULL, NULL), ASSOC_ARRAY_INVALID_PARAM);
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_min_max_null_params)
{
    assoc_array_t arr = assoc_array_create();
    int *num;
    ck_assert_int_eq(assoc_array_min(NULL, &num), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_max(NULL, &num), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_min(arr, NULL), ASSOC_ARRAY_INVALID_PARAM);
    ck_assert_int_eq(assoc_array_max(arr, NULL), ASSOC_ARRAY_INVALID_PARAM);
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_min_max_empty)
{
    assoc_array_t arr = assoc_array_create();
    int *num;
    ck_assert_int_eq(assoc_array_min(arr, &num), ASSOC_ARRAY_NOT_FOUND);
    ck_assert_int_eq(assoc_array_max(arr, &num), ASSOC_ARRAY_NOT_FOUND);
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_insert_find_basic)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(arr, "key1", 10), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key2", 20), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key3", 30), ASSOC_ARRAY_OK);
    
    int *value;
    ck_assert_int_eq(assoc_array_find(arr, "key1", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 10);
    
    ck_assert_int_eq(assoc_array_find(arr, "key2", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 20);
    
    ck_assert_int_eq(assoc_array_find(arr, "key3", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 30);
    
    ck_assert_int_eq(assoc_array_find(arr, "key4", &value), ASSOC_ARRAY_NOT_FOUND);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_insert_duplicate)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(arr, "key1", 10), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key1", 20), ASSOC_ARRAY_KEY_EXISTS);
    
    int *value;
    ck_assert_int_eq(assoc_array_find(arr, "key1", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 10);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_remove_basic)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(arr, "key1", 10), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key2", 20), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key3", 30), ASSOC_ARRAY_OK);
    
    ck_assert_int_eq(assoc_array_remove(arr, "key2"), ASSOC_ARRAY_OK);
    
    int *value;
    ck_assert_int_eq(assoc_array_find(arr, "key1", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 10);
    
    ck_assert_int_eq(assoc_array_find(arr, "key2", &value), ASSOC_ARRAY_NOT_FOUND);
    
    ck_assert_int_eq(assoc_array_find(arr, "key3", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 30);
    
    ck_assert_int_eq(assoc_array_remove(arr, "nonexistent"), ASSOC_ARRAY_NOT_FOUND);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_clear)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(arr, "key1", 10), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key2", 20), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key3", 30), ASSOC_ARRAY_OK);
    
    ck_assert_int_eq(assoc_array_clear(arr), ASSOC_ARRAY_OK);
    
    int *value;
    ck_assert_int_eq(assoc_array_find(arr, "key1", &value), ASSOC_ARRAY_NOT_FOUND);
    
    ck_assert_int_eq(assoc_array_insert(arr, "newkey", 100), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_find(arr, "newkey", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 100);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_each_basic)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(arr, "key1", 10), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key2", 20), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key3", 30), ASSOC_ARRAY_OK);
    
    int sum = 0;
    ck_assert_int_eq(assoc_array_each(arr, sum_values_callback, &sum), ASSOC_ARRAY_OK);
    ck_assert_int_eq(sum, 60);
    
    ck_assert_int_eq(assoc_array_each(arr, increment_values_callback, NULL), ASSOC_ARRAY_OK);
    
    int *value;
    ck_assert_int_eq(assoc_array_find(arr, "key1", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 11);
    ck_assert_int_eq(assoc_array_find(arr, "key2", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 21);
    ck_assert_int_eq(assoc_array_find(arr, "key3", &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 31);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_min_basic)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(arr, "banana", 10), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "apple", 20), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "cherry", 30), ASSOC_ARRAY_OK);
    
    int *value;
    ck_assert_int_eq(assoc_array_min(arr, &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 20);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_max_basic)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(arr, "banana", 10), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "apple", 20), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "cherry", 30), ASSOC_ARRAY_OK);
    
    int *value;
    ck_assert_int_eq(assoc_array_max(arr, &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 30);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_min_max_single)
{
    assoc_array_t arr = assoc_array_create();
    ck_assert_int_eq(assoc_array_insert(arr, "single", 42), ASSOC_ARRAY_OK);
    
    int *value;
    ck_assert_int_eq(assoc_array_min(arr, &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 42);
    
    ck_assert_int_eq(assoc_array_max(arr, &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 42);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_many_elements)
{
    assoc_array_t arr = assoc_array_create();
    
    for (int i = 0; i < 100; i++) {
        char key[20];
        sprintf(key, "key%d", i);
        ck_assert_int_eq(assoc_array_insert(arr, key, i * 10), ASSOC_ARRAY_OK);
    }
    
    for (int i = 0; i < 100; i++) {
        char key[20];
        sprintf(key, "key%d", i);
        int *value;
        ck_assert_int_eq(assoc_array_find(arr, key, &value), ASSOC_ARRAY_OK);
        ck_assert_int_eq(*value, i * 10);
    }
    
    int *value;
    ck_assert_int_eq(assoc_array_min(arr, &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 0);
    
    ck_assert_int_eq(assoc_array_max(arr, &value), ASSOC_ARRAY_OK);
    ck_assert_int_eq(*value, 990);
    
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(test_assoc_array_remove_all)
{
    assoc_array_t arr = assoc_array_create();
    
    ck_assert_int_eq(assoc_array_insert(arr, "key1", 10), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key2", 20), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_insert(arr, "key3", 30), ASSOC_ARRAY_OK);
    
    ck_assert_int_eq(assoc_array_remove(arr, "key1"), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_remove(arr, "key2"), ASSOC_ARRAY_OK);
    ck_assert_int_eq(assoc_array_remove(arr, "key3"), ASSOC_ARRAY_OK);
    
    int *value;
    ck_assert_int_eq(assoc_array_find(arr, "key1", &value), ASSOC_ARRAY_NOT_FOUND);
    ck_assert_int_eq(assoc_array_min(arr, &value), ASSOC_ARRAY_NOT_FOUND);
    ck_assert_int_eq(assoc_array_max(arr, &value), ASSOC_ARRAY_NOT_FOUND);
    
    assoc_array_destroy(&arr);
}
END_TEST

Suite *associative_array_suite(void)
{
    Suite *s;
    TCase *tc_neg;
    TCase *tc_pos;

    s = suite_create("associative_array");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_assoc_array_insert_null_params);
    tcase_add_test(tc_neg, test_assoc_array_find_null_params);
    tcase_add_test(tc_neg, test_assoc_array_remove_null_params);
    tcase_add_test(tc_neg, test_assoc_array_clear_null_params);
    tcase_add_test(tc_neg, test_assoc_array_each_null_params);
    tcase_add_test(tc_neg, test_assoc_array_min_max_null_params);
    tcase_add_test(tc_neg, test_assoc_array_min_max_empty);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_assoc_array_create_destroy);
    tcase_add_test(tc_pos, test_assoc_array_insert_find_basic);
    tcase_add_test(tc_pos, test_assoc_array_insert_duplicate);
    tcase_add_test(tc_pos, test_assoc_array_remove_basic);
    tcase_add_test(tc_pos, test_assoc_array_clear);
    tcase_add_test(tc_pos, test_assoc_array_each_basic);
    tcase_add_test(tc_pos, test_assoc_array_min_basic);
    tcase_add_test(tc_pos, test_assoc_array_max_basic);
    tcase_add_test(tc_pos, test_assoc_array_min_max_single);
    tcase_add_test(tc_pos, test_assoc_array_many_elements);
    tcase_add_test(tc_pos, test_assoc_array_remove_all);
    suite_add_tcase(s, tc_pos);

    return s;
}

int check_associative_array(void)
{
    int no_failed = 0;
    Suite *s;
    SRunner *runner;
    s = associative_array_suite();
    runner = srunner_create(s);
    srunner_run_all(runner, CK_VERBOSE);
    no_failed = srunner_ntests_failed(runner);
    srunner_free(runner);
    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
