#include "my_snprintf.h"
#include <check.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

START_TEST(test_my_snprintf_empty_format)
{
    char buf[10];
    int result = my_snprintf(buf, sizeof(buf), "test");
    int expected = snprintf(buf, sizeof(buf), "test");
    ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_my_snprintf_plain_text)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "Hello World");
    int std_result = snprintf(std_buf, sizeof(std_buf), "Hello World");
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_small_buffer)
{
    char my_buf[5];
    char std_buf[5];
    char test_str[] = "Hello World";
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%s", test_str);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%s", test_str);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_size_zero)
{
    char test_str[] = "Hello World";
    int my_result = my_snprintf(NULL, 0, "%s", test_str);
    int std_result = snprintf(NULL, 0, "%s", test_str);
    
    ck_assert_int_eq(my_result, std_result);
}
END_TEST

START_TEST(test_my_snprintf_d_basic)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", 42);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", 42);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_d_negative)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", -42);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", -42);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_d_zero)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", 0);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", 0);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_d_int_min)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", INT_MIN);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", INT_MIN);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_d_int_max)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", INT_MAX);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", INT_MAX);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_i)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%i", 42);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%i", 42);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_c)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%c", 'A');
    int std_result = snprintf(std_buf, sizeof(std_buf), "%c", 'A');
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_c_null)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%c", '\0');
    int std_result = snprintf(std_buf, sizeof(std_buf), "%c", '\0');
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_int_eq(my_buf[0], '\0');
    ck_assert_int_eq(std_buf[0], '\0');
}
END_TEST

START_TEST(test_my_snprintf_s)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%s", "Hello");
    int std_result = snprintf(std_buf, sizeof(std_buf), "%s", "Hello");
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_s_empty)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%s", "");
    int std_result = snprintf(std_buf, sizeof(std_buf), "%s", "");
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_o_basic)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%o", 63);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%o", 63);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_o_zero)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%o", 0);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%o", 0);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_o_max)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%o", UINT_MAX);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%o", UINT_MAX);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_x_basic)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%x", 255);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%x", 255);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_x_zero)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%x", 0);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%x", 0);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_x_max)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%x", UINT_MAX);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%x", UINT_MAX);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_multiple_specifiers)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "Num: %d, Char: %c, Str: %s", 42, 'X', "test");
    int std_result = snprintf(std_buf, sizeof(std_buf), "Num: %d, Char: %c, Str: %s", 42, 'X', "test");
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_complex_format)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d + %d = %d, %s %c", 2, 3, 5, "letter", 'A');
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d + %d = %d, %s %c", 2, 3, 5, "letter", 'A');
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_octal_decimal_hex_mix)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "dec:%d oct:%o hex:%x", 255, 255, 255);
    int std_result = snprintf(std_buf, sizeof(std_buf), "dec:%d oct:%o hex:%x", 255, 255, 255);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_buffer_overflow)
{
    char my_buf[10];
    char std_buf[10];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", 123456789);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", 123456789);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_buffer_exact_fit)
{
    char my_buf[6];
    char std_buf[6];
    char test_str[] = "Hello";
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%s", test_str);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%s", test_str);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_buffer_one_byte)
{
    char my_buf[1];
    char std_buf[1];
    char test_str[] = "Hello";
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%s", test_str);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%s", test_str);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_int_eq(my_buf[0], '\0');
    ck_assert_int_eq(std_buf[0], '\0');
}
END_TEST

START_TEST(test_my_snprintf_unsigned_to_signed)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", (unsigned int)42);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", (unsigned int)42);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_literal_octal)
{
    char my_buf[100];
    char std_buf[100];
    
    int octal_num = 052;
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", octal_num);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", octal_num);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_literal_hex)
{
    char my_buf[100];
    char std_buf[100];
    
    int hex_num = 0x2A;
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%d", hex_num);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%d", hex_num);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_negative_octal)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%o", -1);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%o", -1);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_negative_hex)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%x", -1);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%x", -1);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_int_min_octal)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%o", INT_MIN);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%o", INT_MIN);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

START_TEST(test_my_snprintf_int_min_hex)
{
    char my_buf[100];
    char std_buf[100];
    
    int my_result = my_snprintf(my_buf, sizeof(my_buf), "%x", INT_MIN);
    int std_result = snprintf(std_buf, sizeof(std_buf), "%x", INT_MIN);
    
    ck_assert_int_eq(my_result, std_result);
    ck_assert_str_eq(my_buf, std_buf);
}
END_TEST

Suite *my_snprintf_suite(void)
{
    Suite *s;
    TCase *tc_core;

    s = suite_create("my_snprintf");

    tc_core = tcase_create("Core");
    tcase_add_test(tc_core, test_my_snprintf_empty_format);
    tcase_add_test(tc_core, test_my_snprintf_plain_text);
    tcase_add_test(tc_core, test_my_snprintf_small_buffer);
    tcase_add_test(tc_core, test_my_snprintf_size_zero);
    tcase_add_test(tc_core, test_my_snprintf_d_basic);
    tcase_add_test(tc_core, test_my_snprintf_d_negative);
    tcase_add_test(tc_core, test_my_snprintf_d_zero);
    tcase_add_test(tc_core, test_my_snprintf_d_int_min);
    tcase_add_test(tc_core, test_my_snprintf_d_int_max);
    tcase_add_test(tc_core, test_my_snprintf_i);
    tcase_add_test(tc_core, test_my_snprintf_c);
    tcase_add_test(tc_core, test_my_snprintf_c_null);
    tcase_add_test(tc_core, test_my_snprintf_s);
    tcase_add_test(tc_core, test_my_snprintf_s_empty);
    tcase_add_test(tc_core, test_my_snprintf_o_basic);
    tcase_add_test(tc_core, test_my_snprintf_o_zero);
    tcase_add_test(tc_core, test_my_snprintf_o_max);
    tcase_add_test(tc_core, test_my_snprintf_x_basic);
    tcase_add_test(tc_core, test_my_snprintf_x_zero);
    tcase_add_test(tc_core, test_my_snprintf_x_max);
    tcase_add_test(tc_core, test_my_snprintf_multiple_specifiers);
    tcase_add_test(tc_core, test_my_snprintf_complex_format);
    tcase_add_test(tc_core, test_my_snprintf_octal_decimal_hex_mix);
    tcase_add_test(tc_core, test_my_snprintf_buffer_overflow);
    tcase_add_test(tc_core, test_my_snprintf_buffer_exact_fit);
    tcase_add_test(tc_core, test_my_snprintf_buffer_one_byte);
    tcase_add_test(tc_core, test_my_snprintf_unsigned_to_signed);
    tcase_add_test(tc_core, test_my_snprintf_literal_octal);
    tcase_add_test(tc_core, test_my_snprintf_literal_hex);
    tcase_add_test(tc_core, test_my_snprintf_negative_octal);
    tcase_add_test(tc_core, test_my_snprintf_negative_hex);
    tcase_add_test(tc_core, test_my_snprintf_int_min_octal);
    tcase_add_test(tc_core, test_my_snprintf_int_min_hex);

    suite_add_tcase(s, tc_core);

    return s;
}

int check_my_snprintf(void)
{
    int no_failed = 0;
    Suite *s;
    SRunner *runner;
    s = my_snprintf_suite();
    runner = srunner_create(s);
    srunner_run_all(runner, CK_VERBOSE);
    no_failed = srunner_ntests_failed(runner);
    srunner_free(runner);
    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}