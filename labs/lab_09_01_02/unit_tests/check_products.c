#include "check_products.h"
#include "defines.h"
#include "products.h"
#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

START_TEST(test_read_products_null_file)
{
    exit_t exit_code = OK;
    product_t *products = NULL;
    size_t products_cnt = 0;

    exit_code = read_products(NULL, &products, &products_cnt);
    ck_assert_int_eq(exit_code, INPUT_ERROR);
}
END_TEST

START_TEST(test_read_products_null_products_cnt)
{
    exit_t exit_code = OK;
    product_t *products = NULL;

    FILE *file = tmpfile();
    ck_assert_ptr_nonnull(file);

    exit_code = read_products(file, &products, NULL);
    ck_assert_int_eq(exit_code, INVALID_PTR);

    if (products)
        free_products(products, 0);

    fclose(file);
}
END_TEST

START_TEST(test_read_products_empty_file)
{
    exit_t exit_code = OK;
    product_t *products = NULL;
    size_t products_cnt = 0;

    FILE *file = tmpfile();
    ck_assert_ptr_nonnull(file);

    exit_code = read_products(file, &products, &products_cnt);
    ck_assert_int_eq(exit_code, INPUT_ERROR);

    if (products)
        free_products(products, products_cnt);

    fclose(file);
}
END_TEST

Suite *read_products_suite(void)
{
    Suite *s;
    TCase *tc_neg;

    s = suite_create("read_products");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_read_products_null_file);
    tcase_add_test(tc_neg, test_read_products_null_products_cnt);
    tcase_add_test(tc_neg, test_read_products_empty_file);
    suite_add_tcase(s, tc_neg);

    return s;
}

START_TEST(test_sort_products_regular)
{
    exit_t exit_code = OK;
    product_t products[3];
    size_t products_cnt = 3;

    products[0].name = malloc(20);
    strcpy(products[0].name, "ProductA");
    products[0].weight = 10.0;
    products[0].volume = 2.0;

    products[1].name = malloc(20);
    strcpy(products[1].name, "ProductB");
    products[1].weight = 15.0;
    products[1].volume = 3.0;

    products[2].name = malloc(20);
    strcpy(products[2].name, "ProductC");
    products[2].weight = 8.0;
    products[2].volume = 2.0;

    exit_code = sort_products(products, products_cnt);
    ck_assert_int_eq(exit_code, OK);

    ck_assert_double_eq_tol(products[0].weight / products[0].volume, 4.0, 0.001);
    ck_assert_double_eq_tol(products[1].weight / products[1].volume, 5.0, 0.001);
    ck_assert_double_eq_tol(products[2].weight / products[2].volume, 5.0, 0.001);

    for (size_t i = 0; i < products_cnt; i++)
        free(products[i].name);
}
END_TEST

START_TEST(test_sort_products_null_ptr)
{
    exit_t exit_code = OK;
    exit_code = sort_products(NULL, 3);
    ck_assert_int_eq(exit_code, INVALID_PTR);
}
END_TEST

START_TEST(test_sort_products_empty)
{
    exit_t exit_code = OK;
    product_t products[1] = { 0 };
    size_t products_cnt = 0;

    exit_code = sort_products(products, products_cnt);
    ck_assert_int_eq(exit_code, EMPTY_OUTPUT);
}
END_TEST

Suite *sort_products_suite(void)
{
    Suite *s;
    TCase *tc_pos;
    TCase *tc_neg;

    s = suite_create("sort_products");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_sort_products_null_ptr);
    tcase_add_test(tc_neg, test_sort_products_empty);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_sort_products_regular);
    suite_add_tcase(s, tc_pos);

    return s;
}

START_TEST(test_filter_products_regular)
{
    exit_t exit_code = OK;
    product_t *products = malloc(3 * sizeof(product_t));
    size_t products_cnt = 3;

    products[0].name = malloc(20);
    strcpy(products[0].name, "Apple_Juice");
    products[0].weight = 1.0;
    products[0].volume = 0.5;

    products[1].name = malloc(20);
    strcpy(products[1].name, "Orange_Juice");
    products[1].weight = 1.2;
    products[1].volume = 0.6;

    products[2].name = malloc(20);
    strcpy(products[2].name, "Apple_Pie");
    products[2].weight = 0.8;
    products[2].volume = 0.3;

    exit_code = filter_products(products, &products_cnt, "Apple");
    ck_assert_int_eq(exit_code, OK);
    ck_assert_int_eq(products_cnt, 2);

    free_products(products, products_cnt);
}
END_TEST

START_TEST(test_filter_products_no_matches)
{
    exit_t exit_code = OK;
    product_t *products = malloc(2 * sizeof(product_t));
    size_t products_cnt = 2;

    products[0].name = malloc(20);
    strcpy(products[0].name, "Orange_Juice");
    products[0].weight = 1.0;
    products[0].volume = 0.5;

    products[1].name = malloc(20);
    strcpy(products[1].name, "Banana_Smoothie");
    products[1].weight = 1.2;
    products[1].volume = 0.6;

    exit_code = filter_products(products, &products_cnt, "Apple");
    ck_assert_int_eq(exit_code, EMPTY_OUTPUT);

    free_products(products, products_cnt);
}
END_TEST

START_TEST(test_filter_products_null_ptr)
{
    exit_t exit_code = OK;
    size_t products_cnt = 3;
    product_t products[1] = { 0 };

    exit_code = filter_products(NULL, &products_cnt, "test");
    ck_assert_int_eq(exit_code, INVALID_PTR);

    exit_code = filter_products(products, NULL, "test");
    ck_assert_int_eq(exit_code, INVALID_PTR);

    exit_code = filter_products(products, &products_cnt, NULL);
    ck_assert_int_eq(exit_code, INVALID_PTR);
}
END_TEST

Suite *filter_products_suite(void)
{
    Suite *s;
    TCase *tc_pos;
    TCase *tc_neg;

    s = suite_create("filter_products");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_filter_products_null_ptr);
    tcase_add_test(tc_neg, test_filter_products_no_matches);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_filter_products_regular);
    suite_add_tcase(s, tc_pos);

    return s;
}

START_TEST(test_free_products_regular)
{
    exit_t exit_code = OK;
    product_t *products = malloc(2 * sizeof(product_t));
    size_t products_cnt = 2;

    products[0].name = malloc(10);
    strcpy(products[0].name, "Product1");
    products[1].name = malloc(10);
    strcpy(products[1].name, "Product2");

    exit_code = free_products(products, products_cnt);
    ck_assert_int_eq(exit_code, OK);
}
END_TEST

START_TEST(test_free_products_null_ptr)
{
    exit_t exit_code = OK;
    exit_code = free_products(NULL, 3);
    ck_assert_int_eq(exit_code, NULL_FREE_PTR_ERR);
}
END_TEST

Suite *free_products_suite(void)
{
    Suite *s;
    TCase *tc_pos;
    TCase *tc_neg;

    s = suite_create("free_products");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_free_products_null_ptr);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_free_products_regular);
    suite_add_tcase(s, tc_pos);

    return s;
}

int check_products(void)
{
    int no_failed = 0;

    SRunner *runner;

    Suite *s1 = read_products_suite();
    Suite *s2 = sort_products_suite();
    Suite *s3 = filter_products_suite();
    Suite *s4 = free_products_suite();

    runner = srunner_create(s1);
    srunner_add_suite(runner, s2);
    srunner_add_suite(runner, s3);
    srunner_add_suite(runner, s4);

    srunner_run_all(runner, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner);

    srunner_free(runner);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
