#include "defines.h"
#include "products.h"
#include <stdio.h>
#include <string.h>

static exit_t parse_args(int argc, char **argv, char **filename, char **filter);

int main(int argc, char **argv)
{
    exit_t exit_code = OK;
    char *filename;
    char *filter;
    exit_code = parse_args(argc, argv, &filename, &filter);

    FILE *file = NULL;
    if (exit_code == OK) 
    {
        file = fopen(filename, "r");
        if (file == NULL)
            exit_code = INPUT_ERROR;
    }

    product_t *products = NULL;
    size_t products_cnt = 0;
    if (exit_code == OK)
        exit_code = read_products(file, &products, &products_cnt);
    if (exit_code == OK)
    {
        if (!filter)
            exit_code = sort_products(products, products_cnt);
        else if (strcmp(filter, "ALL") != 0)
            exit_code = filter_products(products, &products_cnt, filter);
    }

    if (exit_code == OK)
        exit_code = print_products(products, products_cnt);

    if (file != NULL)
        fclose(file);
    free_products(products, products_cnt);
    return exit_code;
}

exit_t parse_args(int argc, char **argv, char **filename, char **filter)
{
    exit_t exit_code = OK;
    if (argc < 2 || argc > 3)
        exit_code = INVALID_ARGS;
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
