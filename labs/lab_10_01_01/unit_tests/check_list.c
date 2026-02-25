#include <stdio.h>
#include "check_list.h"

#include "list.h"
#include "defines.h"
#include <check.h>
#include <stdlib.h>
#include <string.h>

static node_t* create_int_list(int *arr, size_t n);
static int compare_int(const void *a, const void *b);
static void free_int_list(node_t **head);

START_TEST(test_pop_front_empty_list)
{
    node_t *head = NULL;
    void *result = pop_front(&head);
    ck_assert_ptr_null(result);
    ck_assert_ptr_null(head);
}
END_TEST

START_TEST(test_pop_front_null_pointer)
{
    void *result = pop_front(NULL);
    ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_pop_front_single_element)
{
    int data = 42;
    node_t *head = malloc(sizeof(node_t));
    head->data = &data;
    head->next = NULL;

    void *result = pop_front(&head);
    ck_assert_ptr_eq(result, &data);
    ck_assert_ptr_null(head);
}
END_TEST

START_TEST(test_pop_front_multiple_elements)
{
    int data[] = { 1, 2, 3 };
    node_t *head = create_int_list(data, 3);

    void *result = pop_front(&head);
    ck_assert_ptr_eq(result, &data[0]);
    ck_assert_int_eq(*(int*)head->data, 2);
    ck_assert_int_eq(*(int*)head->next->data, 3);

    free_int_list(&head);
}
END_TEST

START_TEST(test_pop_back_empty_list)
{
    node_t *head = NULL;
    void *result = pop_back(&head);
    ck_assert_ptr_null(result);
    ck_assert_ptr_null(head);
}
END_TEST

START_TEST(test_pop_back_null_pointer)
{
    void *result = pop_back(NULL);
    ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_pop_back_single_element)
{
    int data = 42;
    node_t *head = malloc(sizeof(node_t));
    head->data = &data;
    head->next = NULL;

    void *result = pop_back(&head);
    ck_assert_ptr_eq(result, &data);
    ck_assert_ptr_null(head);
}
END_TEST

START_TEST(test_pop_back_multiple_elements)
{
    int data[] = { 1, 2, 3 };
    node_t *head = create_int_list(data, 3);

    void *result = pop_back(&head);
    ck_assert_ptr_eq(result, &data[2]);
    ck_assert_int_eq(*(int*)head->data, 1);
    ck_assert_int_eq(*(int*)head->next->data, 2);
    ck_assert_ptr_null(head->next->next);

    free_int_list(&head);
}
END_TEST

START_TEST(test_copy_null_parameters)
{
    node_t *head = NULL;
    node_t *new_head = NULL;
    
    exit_t result = copy(NULL, &new_head);
    ck_assert_int_eq(result, NULL_PTR_ERR);
    
    result = copy(head, NULL);
    ck_assert_int_eq(result, NULL_PTR_ERR);
}
END_TEST

START_TEST(test_copy_empty_list)
{
    node_t *head = NULL;
    node_t *new_head = NULL;
    
    exit_t result = copy(head, &new_head);
    ck_assert_int_eq(result, NULL_PTR_ERR);
}
END_TEST

START_TEST(test_copy_single_element)
{
    int data = 42;
    node_t *head = malloc(sizeof(node_t));
    head->data = &data;
    head->next = NULL;

    node_t *new_head = NULL;
    exit_t result = copy(head, &new_head);
    
    ck_assert_int_eq(result, OK);
    ck_assert_ptr_nonnull(new_head);
    ck_assert_ptr_eq(new_head->data, &data);
    ck_assert_ptr_null(new_head->next);

    free_list(&head);
    free_list(&new_head);
}
END_TEST

START_TEST(test_copy_multiple_elements)
{
    node_t *head = create_int_list((int[]){1, 2, 3}, 3);

    node_t *new_head = NULL;
    exit_t result = copy(head, &new_head);
    
    ck_assert_int_eq(result, OK);
    ck_assert_ptr_nonnull(new_head);
    
    node_t *orig = head;
    node_t *copy = new_head;
    while (orig && copy)
    {
        ck_assert_ptr_eq(orig->data, copy->data);
        orig = orig->next;
        copy = copy->next;
    }
    ck_assert_ptr_null(orig);
    ck_assert_ptr_null(copy);

    free_list(&head);
    free_list(&new_head);
}
END_TEST

START_TEST(test_sort_empty_list)
{
    node_t *head = NULL;
    node_t *result = sort(head, compare_int);
    ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_sort_single_element)
{
    int data = 42;
    node_t *head = malloc(sizeof(node_t));
    head->data = &data;
    head->next = NULL;

    node_t *result = sort(head, compare_int);
    
    ck_assert_ptr_nonnull(result);
    ck_assert_ptr_eq(result->data, &data);
    ck_assert_ptr_null(result->next);

    free_list(&result);
}
END_TEST

START_TEST(test_sort_already_sorted)
{
    node_t *head = create_int_list((int[]){1, 2, 3, 4, 5}, 5);
    node_t *result = sort(head, compare_int);
    
    ck_assert_ptr_nonnull(result);
    
    node_t *current = result;
    int expected[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5 && current; i++, current = current->next)
    {
        ck_assert_int_eq(*(int*)current->data, expected[i]);
    }

    free_list(&result);
}
END_TEST

START_TEST(test_sort_reverse_sorted)
{
    node_t *head = create_int_list((int[]){5, 4, 3, 2, 1}, 5);
    node_t *result = sort(head, compare_int);
    
    ck_assert_ptr_nonnull(result);
    
    node_t *current = result;
    int expected[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5 && current; i++, current = current->next)
    {
        ck_assert_int_eq(*(int*)current->data, expected[i]);
    }

    free_list(&result);
}
END_TEST

START_TEST(test_sort_with_duplicates)
{
    node_t *head = create_int_list((int[]){3, 1, 2, 1, 3}, 5);
    node_t *result = sort(head, compare_int);
    
    ck_assert_ptr_nonnull(result);
    
    node_t *current = result;
    int expected[] = {1, 1, 2, 3, 3};
    for (int i = 0; i < 5 && current; i++, current = current->next)
    {
        ck_assert_int_eq(*(int*)current->data, expected[i]);
    }

    free_list(&result);
}
END_TEST

START_TEST(test_free_list_null_pointer)
{
    exit_t result = free_list(NULL);
    ck_assert_int_eq(result, NULL_PTR_ERR);
}
END_TEST

START_TEST(test_free_list_empty_list)
{
    node_t *head = NULL;
    exit_t result = free_list(&head);
    ck_assert_int_eq(result, OK);
    ck_assert_ptr_null(head);
}
END_TEST

START_TEST(test_free_list_multiple_elements)
{
    node_t *head = create_int_list((int[]){1, 2, 3}, 3);
    exit_t result = free_list(&head);
    
    ck_assert_int_eq(result, OK);
    ck_assert_ptr_null(head);
}
END_TEST

START_TEST(test_sorted_insert_null_parameters)
{
    sorted_insert(NULL, NULL, NULL);
}
END_TEST

START_TEST(test_sorted_insert_into_empty)
{
    int data = 42;
    node_t *element = malloc(sizeof(node_t));
    element->data = &data;
    element->next = NULL;

    node_t *head = NULL;
    sorted_insert(&head, element, compare_int);
    
    ck_assert_ptr_eq(head, element);
    ck_assert_ptr_null(head->next);

    free_list(&head);
}
END_TEST

START_TEST(test_sorted_insert_at_beginning)
{
    node_t *head = create_int_list((int[]){2, 3}, 2);
    int data = 1;
    node_t *element = malloc(sizeof(node_t));
    element->data = &data;
    element->next = NULL;

    sorted_insert(&head, element, compare_int);
    
    ck_assert_ptr_eq(head, element);
    ck_assert_int_eq(*(int*)head->data, 1);
    ck_assert_int_eq(*(int*)head->next->data, 2);

    free_list(&head);
}
END_TEST

START_TEST(test_sorted_insert_at_end)
{
    node_t *head = create_int_list((int[]){1, 2}, 2);
    int data = 3;
    node_t *element = malloc(sizeof(node_t));
    element->data = &data;
    element->next = NULL;

    sorted_insert(&head, element, compare_int);
    
    ck_assert_int_eq(*(int*)head->data, 1);
    ck_assert_int_eq(*(int*)head->next->data, 2);
    ck_assert_int_eq(*(int*)head->next->next->data, 3);
    ck_assert_ptr_null(head->next->next->next);

    free_list(&head);
}
END_TEST

static node_t* create_int_list(int *arr, size_t n)
{
    if (n == 0) return NULL;
    
    node_t *head = malloc(sizeof(node_t));
    head->data = &arr[0];
    head->next = NULL;
    
    node_t *current = head;
    for (size_t i = 1; i < n; i++)
    {
        node_t *new_node = malloc(sizeof(node_t));
        new_node->data = &arr[i];
        new_node->next = NULL;
        current->next = new_node;
        current = new_node;
    }
    
    return head;
}

static int compare_int(const void *a, const void *b)
{
    return *(int*)a - *(int*)b;
}

static void free_int_list(node_t **head)
{
    free_list(head);
}

Suite *pop_front_suite(void)
{
    Suite *s = suite_create("pop_front");
    TCase *tc = tcase_create("core");
    
    tcase_add_test(tc, test_pop_front_empty_list);
    tcase_add_test(tc, test_pop_front_null_pointer);
    tcase_add_test(tc, test_pop_front_single_element);
    tcase_add_test(tc, test_pop_front_multiple_elements);
    
    suite_add_tcase(s, tc);
    return s;
}

Suite *pop_back_suite(void)
{
    Suite *s = suite_create("pop_back");
    TCase *tc = tcase_create("core");
    
    tcase_add_test(tc, test_pop_back_empty_list);
    tcase_add_test(tc, test_pop_back_null_pointer);
    tcase_add_test(tc, test_pop_back_single_element);
    tcase_add_test(tc, test_pop_back_multiple_elements);
    
    suite_add_tcase(s, tc);
    return s;
}

Suite *copy_suite(void)
{
    Suite *s = suite_create("copy");
    TCase *tc = tcase_create("core");
    
    tcase_add_test(tc, test_copy_null_parameters);
    tcase_add_test(tc, test_copy_empty_list);
    tcase_add_test(tc, test_copy_single_element);
    tcase_add_test(tc, test_copy_multiple_elements);
    
    suite_add_tcase(s, tc);
    return s;
}

Suite *sort_suite(void)
{
    Suite *s = suite_create("sort");
    TCase *tc = tcase_create("core");
    
    tcase_add_test(tc, test_sort_empty_list);
    tcase_add_test(tc, test_sort_single_element);
    tcase_add_test(tc, test_sort_already_sorted);
    tcase_add_test(tc, test_sort_reverse_sorted);
    tcase_add_test(tc, test_sort_with_duplicates);
    
    suite_add_tcase(s, tc);
    return s;
}

Suite *free_list_suite(void)
{
    Suite *s = suite_create("free_list");
    TCase *tc = tcase_create("core");
    
    tcase_add_test(tc, test_free_list_null_pointer);
    tcase_add_test(tc, test_free_list_empty_list);
    tcase_add_test(tc, test_free_list_multiple_elements);
    
    suite_add_tcase(s, tc);
    return s;
}

Suite *sorted_insert_suite(void)
{
    Suite *s = suite_create("sorted_insert");
    TCase *tc = tcase_create("core");
    
    tcase_add_test(tc, test_sorted_insert_null_parameters);
    tcase_add_test(tc, test_sorted_insert_into_empty);
    tcase_add_test(tc, test_sorted_insert_at_beginning);
    tcase_add_test(tc, test_sorted_insert_at_end);
    
    suite_add_tcase(s, tc);
    return s;
}

int run_pop_front_tests(void)
{
    int failures = 0;
    Suite *s = pop_front_suite();
    SRunner *sr = srunner_create(s);
    
    srunner_run_all(sr, CK_NORMAL);
    failures = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return failures;
}

int run_pop_back_tests(void)
{
    int failures = 0;
    Suite *s = pop_back_suite();
    SRunner *sr = srunner_create(s);
    
    srunner_run_all(sr, CK_NORMAL);
    failures = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return failures;
}

int run_copy_tests(void)
{
    int failures = 0;
    Suite *s = copy_suite();
    SRunner *sr = srunner_create(s);
    
    srunner_run_all(sr, CK_NORMAL);
    failures = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return failures;
}

int run_sort_tests(void)
{
    int failures = 0;
    Suite *s = sort_suite();
    SRunner *sr = srunner_create(s);
    
    srunner_run_all(sr, CK_NORMAL);
    failures = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return failures;
}

int run_free_list_tests(void)
{
    int failures = 0;
    Suite *s = free_list_suite();
    SRunner *sr = srunner_create(s);
    
    srunner_run_all(sr, CK_NORMAL);
    failures = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return failures;
}

int run_sorted_insert_tests(void)
{
    int failures = 0;
    Suite *s = sorted_insert_suite();
    SRunner *sr = srunner_create(s);
    
    srunner_run_all(sr, CK_NORMAL);
    failures = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return failures;
}

int check_list(void)
{
    int total_failures = 0;
    
    total_failures += run_pop_front_tests();
    total_failures += run_pop_back_tests();
    total_failures += run_copy_tests();
    total_failures += run_sort_tests();
    total_failures += run_free_list_tests();
    total_failures += run_sorted_insert_tests();
    
    return (total_failures == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}