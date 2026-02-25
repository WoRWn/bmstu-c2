#include "my_snprintf.h"
#include <stdarg.h>
#include <math.h>
#include <limits.h>


enum num_systems
{
    OCTAL = 8,
    DECIMAL = 10,
    HEXADECIMAL = 16
};

static void parse_int_specifier(char *str, size_t size, int value, size_t *converted_size);
static void parse_char_specifier(char *str, size_t size, char ch, size_t *converted_size);
static void parse_str_specifier(char *str, size_t size, char *s, size_t *converted_size);
static void parse_oct_specifier(char *str, size_t size, unsigned oct, size_t *converted_size);
static void parse_hex_specifier(char *str, size_t size, unsigned hex, size_t *converted_size);

int my_snprintf(char *str, size_t size, const char *format, ...)
{
    size_t converted_size = 0;
    va_list vl;
    va_start(vl, format);
    while (*format != '\0')
    {
        if (*format != '%')
        {
            if (str && converted_size < size)
                str[converted_size] = *format;
            converted_size++;
        }
        else
        {
            format++;
            switch (*format)
            {
                case 'i':
                case 'd':
                    parse_int_specifier(str, size, va_arg(vl, int), &converted_size);
                    break;
                case 'c':
                    parse_char_specifier(str, size, va_arg(vl, int), &converted_size);
                    break;
                case 's':
                    parse_str_specifier(str, size, va_arg(vl, char *), &converted_size);
                    break;
                case 'o':
                    parse_oct_specifier(str, size, va_arg(vl, unsigned), &converted_size);
                    break;
                case 'x':
                    parse_hex_specifier(str, size, va_arg(vl, unsigned), &converted_size);
                    break;
            }
        }
        format++;
    }
    va_end(vl);
    if (size > 0)
    {
        if (converted_size < size)
            str[converted_size] = '\0';
        else
            str[size - 1] = '\0';
    }
    return converted_size;
}

static void parse_int_specifier(char *str, size_t size, int value, size_t *converted_size)
{
    int is_int_min = 0;
    if (value < 0)
    {
        if (str && *converted_size < size)
            str[*converted_size] = '-';
        (*converted_size)++;
        if (value == INT_MIN)
        {
            is_int_min = 1;
            value += 1;
        }
        value = -value;
    }

    size_t len = 0;
    int temp_value = value;
    do
    {
        len++;
        temp_value /= DECIMAL;
    } while (temp_value > 0);

    for (size_t i = len; i-- > 0;)
    {
        int div = 1;
        for (size_t j = 0; j < i; j++)
            div *= DECIMAL;
        
        int digit = (value / div) % DECIMAL;
        if (str && *converted_size < size)
        {
            if (is_int_min && i == 0)
                str[*converted_size] = '0' + digit + 1;
            else
                str[*converted_size] = '0' + digit;
        }
        (*converted_size)++;
    }
}

static void parse_char_specifier(char *str, size_t size, char ch, size_t *converted_size)
{
    if (str && *converted_size < size)
        str[*converted_size] = ch;
    (*converted_size)++;
}

static void parse_str_specifier(char *str, size_t size, char *s, size_t *converted_size)
{
    while (*s != '\0')
    {
        if (str && *converted_size < size)
            str[*converted_size] = *s;
        (*converted_size)++;
        s++;
    }
}

static void parse_oct_specifier(char *str, size_t size, unsigned oct, size_t *converted_size)
{
    size_t len = 0;
    unsigned temp_oct = oct;
    do
    {
        len++;
        temp_oct /= OCTAL;
    } while (temp_oct > 0);

    for (size_t i = len; i-- > 0;)
    {
        unsigned div = 1;
        for (size_t j = 0; j < i; j++)
            div *= OCTAL;

        unsigned digit = (oct / div) % OCTAL;
        if (str && *converted_size < size)
            str[*converted_size] = '0' + digit;
        (*converted_size)++;
    }
}

static void parse_hex_specifier(char *str, size_t size, unsigned hex, size_t *converted_size)
{
    size_t len = 0;
    unsigned temp_hex = hex;
    do
    {
        len++;
        temp_hex /= HEXADECIMAL;
    } while (temp_hex > 0);

    for (size_t i = len; i-- > 0;)
    {
        unsigned div = 1;
        for (size_t j = 0; j < i; j++)
            div *= HEXADECIMAL;

        unsigned digit = (hex / div) % HEXADECIMAL;
        if (str && *converted_size < size)
        {
            if (digit < DECIMAL)
                str[*converted_size] = '0' + digit;
            else
                str[*converted_size] = 'a' + digit - DECIMAL;
        }
        (*converted_size)++;
    }
}
