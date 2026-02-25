#include "defines.h"
#include "products.h"
#include <stdio.h>
#include <string.h>

static exit_t parse_args(int argc, char **argv, char **filename, char **filter);

int main(int argc, char **argv)
{
    exit_t exit_code = OK_EXIT_CODE;
    char *filename;
    char *filter;
    exit_code = parse_args(argc, argv, &filename, &filter);

    FILE *file = NULL;
    if (exit_code == OK_EXIT_CODE)
    {
        file = fopen(filename, "r");
        if (file == NULL)
            exit_code = INPUT_ERROR_EXIT_CODE;
    }

    product_t products[PRODUCTS_CNT];
    size_t products_cnt = 0;
    if (exit_code == OK_EXIT_CODE)
    {
        exit_code = read_products(file, products, &products_cnt);
        if (products_cnt == 0)
            exit_code = INPUT_ERROR_EXIT_CODE;
    }

    if (exit_code == OK_EXIT_CODE)
    {
        if (!filter)
            exit_code = sort_products(products, products_cnt);
        else if (strcmp(filter, "ALL") != 0)
            exit_code = filter_products(products, &products_cnt, filter);
    }

    if (exit_code == OK_EXIT_CODE)
        exit_code = print_products(products, products_cnt);

    if (file != NULL)
        fclose(file);
    return exit_code;
}

exit_t parse_args(int argc, char **argv, char **filename, char **filter)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (argc < 2 || argc > 3)
        exit_code = INVALID_ARGS_EXIT_CODE;
    else
    {
        *filename = argv[1];
        if (argc == 3)
            *filter = argv[2];
        else
            *filter = NULL;
    }
    return exit_code;
}
