#include "defines.h"
#include <stdio.h>
#include <string.h>

static exit_t read_product(FILE *file, product_t *product);

exit_t read_product(FILE *file, product_t *product)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (!file)
        exit_code = INPUT_ERROR_EXIT_CODE;
    else if (!product)
        exit_code = INVALID_PTR_EXIT_CODE;
    else if (fgets(product->name, sizeof(product->name), file) == NULL)
        exit_code = INPUT_ERROR_EXIT_CODE;
    else
        product->name[strcspn(product->name, "\n")] = '\0';

    if (exit_code == OK_EXIT_CODE && (fscanf(file, "%lf\n", &product->weight) != 1 || product->weight <= 0))
        exit_code = INPUT_ERROR_EXIT_CODE;
    if (exit_code == OK_EXIT_CODE && (fscanf(file, "%lf\n", &product->volume) != 1 || product->volume <= 0))
        exit_code = INPUT_ERROR_EXIT_CODE;
    return exit_code;
}

exit_t read_products(FILE *file, product_t *products, size_t *products_cnt)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (!file)
        exit_code = INPUT_ERROR_EXIT_CODE;
    else if (!products || !products_cnt)
        exit_code = INVALID_PTR_EXIT_CODE;
    while (exit_code == OK_EXIT_CODE && !feof(file))
    {
        if (*products_cnt >= PRODUCTS_CNT)
            exit_code = INPUT_ERROR_EXIT_CODE;
        else
        {
            exit_code = read_product(file, products + *products_cnt);
            if (exit_code == OK_EXIT_CODE)
                (*products_cnt)++;
        }
    }
    return exit_code;
}

exit_t sort_products(product_t *products, size_t products_cnt)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (!products)
        exit_code = INVALID_PTR_EXIT_CODE;
    else if (products_cnt == 0)
        exit_code = EMPTY_OUTPUT_EXIT_CODE;
    else
    {
        for (size_t i = 1; i < products_cnt; i++)
        {
            int j = i - 1;
            product_t key = products[i];
            while (j >= 0 && key.weight / key.volume < products[j].weight / products[j].volume)
            {
                products[j + 1] = products[j];
                j -= 1;
            }
            products[j + 1] = key;
        }
    }
    return exit_code;
}

exit_t print_products(const product_t *products, size_t products_cnt)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (!products)
        exit_code = INVALID_PTR_EXIT_CODE;
    else if (products_cnt == 0)
        exit_code = EMPTY_OUTPUT_EXIT_CODE;
    else
    {
        for (size_t i = 0; i < products_cnt; i++)
        {
            printf("%s\n", products[i].name);
            printf("%lf\n", products[i].weight);
            printf("%lf\n", products[i].volume);
        }
    }
    return exit_code;
}

exit_t filter_products(product_t *products, size_t *products_cnt, char *filter)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (!products || !filter || !products_cnt)
        exit_code = INVALID_PTR_EXIT_CODE;
    else if (*products_cnt == 0)
        exit_code = EMPTY_OUTPUT_EXIT_CODE;
    else
    {
        size_t filtered_cnt = 0;
        for (size_t i = 0; i < *products_cnt; i++)
            if (strncmp(products[i].name, filter, strlen(filter)) == 0)
                products[filtered_cnt++] = products[i];
        if (filtered_cnt == 0)
            exit_code = EMPTY_OUTPUT_EXIT_CODE;
        else
            *products_cnt = filtered_cnt;
    }
    return exit_code;
}
