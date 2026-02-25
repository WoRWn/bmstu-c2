#include "polynomial_op.h"
#include "defines.h"
#include <check.h>
#include <stdlib.h>
#include <stdio.h>
#include "polynomial_io.h"

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

START_TEST(test_input_polynomial_null_ptr)
{
    exit_t exit_code = input_polynomial(NULL);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
}
END_TEST

START_TEST(test_calc_polynomial_sum_null_ptr)
{
    node_t *pol1 = NULL;
    node_t *pol2 = NULL;
    node_t *res = NULL;
    
    exit_t exit_code = calc_polynomial_sum(NULL, pol2, &res);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
    
    exit_code = calc_polynomial_sum(pol1, NULL, &res);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
    
    exit_code = calc_polynomial_sum(pol1, pol2, NULL);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
}
END_TEST

START_TEST(test_calc_polynomial_sum_equal_length)
{
    node_t *pol1 = NULL;
    node_t *pol2 = NULL;
    node_t *res = NULL;
    
    node_t *node1 = malloc(sizeof(node_t));
    node_t *node2 = malloc(sizeof(node_t));
    node_t *node3 = malloc(sizeof(node_t));
    node_t *node4 = malloc(sizeof(node_t));
    node_t *node5 = malloc(sizeof(node_t));
    node_t *node6 = malloc(sizeof(node_t));
    
    node1->value = 1; node1->next = node2;
    node2->value = 2; node2->next = node3;
    node3->value = 3; node3->next = NULL;
    
    node4->value = 4; node4->next = node5;
    node5->value = 5; node5->next = node6;
    node6->value = 6; node6->next = NULL;
    
    pol1 = node1;
    pol2 = node4;
    
    exit_t exit_code = calc_polynomial_sum(pol1, pol2, &res);
    ck_assert_int_eq(exit_code, OK);
    
    ck_assert_int_eq(res->value, 5);
    ck_assert_int_eq(res->next->value, 7);
    ck_assert_int_eq(res->next->next->value, 9);
    
    free_polynomial(pol1);
    free_polynomial(pol2);
    free_polynomial(res);
}
END_TEST

START_TEST(test_calc_polynomial_sum_different_length)
{
    node_t *pol1 = NULL;
    node_t *pol2 = NULL;
    node_t *res = NULL;
    
    node_t *node1 = malloc(sizeof(node_t));
    node_t *node2 = malloc(sizeof(node_t));
    node_t *node3 = malloc(sizeof(node_t));
    node_t *node4 = malloc(sizeof(node_t));
    node_t *node5 = malloc(sizeof(node_t));
    
    node1->value = 1; node1->next = node2;
    node2->value = 2; node2->next = NULL;
    
    node3->value = 3; node3->next = node4;
    node4->value = 4; node4->next = node5;
    node5->value = 5; node5->next = NULL;
    
    pol1 = node1;
    pol2 = node3;
    
    exit_t exit_code = calc_polynomial_sum(pol1, pol2, &res);
    ck_assert_int_eq(exit_code, OK);
    
    ck_assert_int_eq(res->value, 3);
    ck_assert_int_eq(res->next->value, 5);
    ck_assert_int_eq(res->next->next->value, 7);
    
    free_polynomial(pol1);
    free_polynomial(pol2);
    free_polynomial(res);
}
END_TEST

START_TEST(test_calc_polynomial_by_value_null_ptr)
{
    node_t *pol = NULL;
    int res;
    
    exit_t exit_code = calc_polynomial_by_value(NULL, 2.0, &res);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
    
    exit_code = calc_polynomial_by_value(pol, 2.0, NULL);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
}
END_TEST

START_TEST(test_calc_polynomial_by_value_usual)
{
    node_t *pol = NULL;
    int res = 0.0;
    
    node_t *node1 = malloc(sizeof(node_t));
    node_t *node2 = malloc(sizeof(node_t));
    node_t *node3 = malloc(sizeof(node_t));
    
    node1->value = 1; node1->next = node2;
    node2->value = 2; node2->next = node3;
    node3->value = 3; node3->next = NULL;
    
    pol = node1;
    
    exit_t exit_code = calc_polynomial_by_value(pol, 2.0, &res);
    ck_assert_int_eq(exit_code, OK);
    ck_assert_double_eq_tol(res, 11.0, 1e-6);
    
    free_polynomial(pol);
}
END_TEST

START_TEST(test_calc_polynomial_derivative_null_ptr)
{
    node_t *pol = NULL;
    node_t *der = NULL;
    
    exit_t exit_code = calc_polynomial_derivative(NULL, &der);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
    
    exit_code = calc_polynomial_derivative(pol, NULL);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
}
END_TEST

START_TEST(test_calc_polynomial_derivative_usual)
{
    node_t *pol = NULL;
    node_t *der = NULL;
    
    node_t *node1 = malloc(sizeof(node_t));
    node_t *node2 = malloc(sizeof(node_t));
    node_t *node3 = malloc(sizeof(node_t));
    
    node1->value = 1; node1->next = node2;
    node2->value = 2; node2->next = node3;
    node3->value = 3; node3->next = NULL;
    
    pol = node1;
    
    exit_t exit_code = calc_polynomial_derivative(pol, &der);
    ck_assert_int_eq(exit_code, OK);
    
    ck_assert_int_eq(der->value, 2);
    ck_assert_int_eq(der->next->value, 2);
    
    free_polynomial(pol);
    free_polynomial(der);
}
END_TEST 

START_TEST(test_divide_polynomial_by_power_null_ptr)
{
    node_t *pol = NULL;
    node_t *odd = NULL;
    node_t *even = NULL;
    
    exit_t exit_code = divide_polynomial_by_power(NULL, &odd, &even);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
    
    exit_code = divide_polynomial_by_power(pol, NULL, &even);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
    
    exit_code = divide_polynomial_by_power(pol, &odd, NULL);
    ck_assert_int_eq(exit_code, NULL_PTR_ERR);
}
END_TEST

START_TEST(test_divide_polynomial_by_power_usual)
{
    node_t *pol = NULL;
    node_t *odd = NULL;
    node_t *even = NULL;
    
    node_t *node1 = malloc(sizeof(node_t));
    node_t *node2 = malloc(sizeof(node_t));
    node_t *node3 = malloc(sizeof(node_t));
    node_t *node4 = malloc(sizeof(node_t));
    
    node1->value = 1; node1->next = node2;
    node2->value = 2; node2->next = node3;
    node3->value = 3; node3->next = node4;
    node4->value = 4; node4->next = NULL;
    
    pol = node1;
    
    exit_t exit_code = divide_polynomial_by_power(pol, &odd, &even);
    ck_assert_int_eq(exit_code, OK);
    
    ck_assert_int_eq(even->value, 1);
    ck_assert_int_eq(even->next->value, 3);
    ck_assert_int_eq(odd->value, 2);
    ck_assert_int_eq(odd->next->value, 4);
    
    free_polynomial(pol);
    free_polynomial(odd);
    free_polynomial(even);
}
END_TEST

Suite *polynomial_suite(void)
{
    Suite *s;
    TCase *tc_neg;
    TCase *tc_pos;

    s = suite_create("polynomial");

    tc_neg = tcase_create("negatives");
    tcase_add_test(tc_neg, test_input_polynomial_null_ptr);
    tcase_add_test(tc_neg, test_calc_polynomial_sum_null_ptr);
    tcase_add_test(tc_neg, test_calc_polynomial_by_value_null_ptr);
    tcase_add_test(tc_neg, test_calc_polynomial_derivative_null_ptr);
    tcase_add_test(tc_neg, test_divide_polynomial_by_power_null_ptr);
    suite_add_tcase(s, tc_neg);

    tc_pos = tcase_create("positives");
    tcase_add_test(tc_pos, test_calc_polynomial_sum_equal_length);
    tcase_add_test(tc_pos, test_calc_polynomial_sum_different_length);
    tcase_add_test(tc_pos, test_calc_polynomial_by_value_usual);
    tcase_add_test(tc_pos, test_calc_polynomial_derivative_usual);
    tcase_add_test(tc_pos, test_divide_polynomial_by_power_usual);
    suite_add_tcase(s, tc_pos);

    return s;
}

int check_polynomial(void)
{
    int no_failed = 0;
    Suite *s;
    SRunner *runner;
    s = polynomial_suite();
    runner = srunner_create(s);
    srunner_run_all(runner, CK_VERBOSE);
    no_failed = srunner_ntests_failed(runner);
    srunner_free(runner);
    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
