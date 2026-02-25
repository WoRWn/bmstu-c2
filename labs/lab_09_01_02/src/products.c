#include "defines.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_STRUCT_CNT 4
#define BUF_LEN 4

static exit_t read_product(FILE *file, product_t *product);
static exit_t read_num(FILE *file, double *num);
static exit_t read_dynamic_line_part(FILE *file, char **line, size_t *total_len, size_t *max_size);

exit_t read_products(FILE *file, product_t **products, size_t *products_cnt)
{
    exit_t exit_code = OK;
    if (!file)
        exit_code = INPUT_ERROR;
    else if (!products_cnt)
        exit_code = INVALID_PTR;
    else
    {
        *products = malloc(MIN_STRUCT_CNT * sizeof(product_t));
        if (!*products)
            exit_code = ALLOC_ERR;
    }
    size_t max_products_cnt = MIN_STRUCT_CNT;
    while (exit_code == OK)
    {
        if (*products_cnt >= max_products_cnt)
        {
            max_products_cnt *= 2;
            product_t *temp = realloc(*products, max_products_cnt * sizeof(product_t));   
            if (!temp)
                exit_code = ALLOC_ERR;
            else
                *products = temp; 
        }           
        else
        {
            exit_code = read_product(file, *products + *products_cnt);
            if (exit_code == OK)
                (*products_cnt)++;
            else if (exit_code == END_OF_FILE && *products_cnt <= 0)
                exit_code = INPUT_ERROR;
        }
    }
    if (exit_code == END_OF_FILE)
        exit_code = OK;
    return exit_code;
}

exit_t sort_products(product_t *products, size_t products_cnt)
{
    exit_t exit_code = OK;
    if (!products)
        exit_code = INVALID_PTR;
    else if (products_cnt == 0)
        exit_code = EMPTY_OUTPUT;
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
    exit_t exit_code = OK;
    if (!products)
        exit_code = INVALID_PTR;
    else if (products_cnt == 0)
        exit_code = EMPTY_OUTPUT;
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
    exit_t exit_code = OK;
    if (!products || !filter || !products_cnt)
        exit_code = INVALID_PTR;
    else if (*products_cnt == 0)
        exit_code = EMPTY_OUTPUT;
    else
    {
        size_t filtered_cnt = 0;
        for (size_t i = 0; i < *products_cnt; i++)
            if (strncmp(products[i].name, filter, strlen(filter)) == 0)
            {
                if (i != filtered_cnt)
                {
                    if (products[filtered_cnt].name)
                        free(products[filtered_cnt].name);
                    products[filtered_cnt] = products[i];
                    products[i].name = NULL;
                }
                filtered_cnt++;
            }
            else if (products[i].name)
            {
                free(products[i].name);
                products[i].name = NULL;
            }

        if (filtered_cnt == 0)
            exit_code = EMPTY_OUTPUT;
        else
            *products_cnt = filtered_cnt;
    }
    return exit_code;
}

exit_t free_products(product_t *products, size_t products_cnt)
{
    exit_t exit_code = OK;
    if (!products)
        exit_code = NULL_FREE_PTR_ERR;
    else
    {
        for (size_t i = 0; i < products_cnt; i++)
            free(products[i].name);
        free(products);
    }
    return exit_code;
}

static exit_t read_product(FILE *file, product_t *product)
{
    exit_t exit_code = OK;
    if (!file)
        exit_code = INPUT_ERROR;
    else if (!product)
        exit_code = INVALID_PTR;
    else
    {
        product->name = malloc(BUF_LEN * sizeof(char));
        if (!product->name)
            exit_code = ALLOC_ERR;
        else
            product->name[0] = '\0';
    }

    size_t total_len = 0;
    size_t max_size = BUF_LEN;
    while (exit_code == OK)
        exit_code = read_dynamic_line_part(file, &product->name, &total_len, &max_size);

    if (exit_code == END_OF_LINE)
    {
        exit_code = OK;
        if (read_num(file, &product->weight) != OK)
            exit_code = INPUT_ERROR;
        else if (read_num(file, &product->volume) != OK)
            exit_code = INPUT_ERROR;
    }
    if (exit_code != OK)
    {
        free(product->name);
        product->name = NULL;
    }
    return exit_code;
}

static exit_t read_dynamic_line_part(FILE *file, char **line, size_t *total_len, size_t *max_size)
{
    exit_t exit_code = OK;
    if (fgets(*line + *total_len, *max_size - *total_len, file) == NULL)
        exit_code = (feof(file) && *total_len == 0) ? END_OF_FILE : INPUT_ERROR;
    else
    {  
        size_t chunk_len = strlen(*line + *total_len);
        *total_len += chunk_len;
        if (*total_len > 0 && (*line)[*total_len - 1] == '\n')
        {
            (*line)[*total_len - 1] = '\0';
            exit_code = END_OF_LINE;
        }
        else
        {
            *max_size += BUF_LEN;
            char *temp = realloc(*line, *max_size * sizeof(char));
            if (!temp)
                exit_code = ALLOC_ERR;
            else
                *line = temp;
        }
    }
    return exit_code;
}

static exit_t read_num(FILE *file, double *num)
{
    exit_t exit_code = OK;
    if ((fscanf(file, "%lf\n", num) != 1 || *num <= 0))
        exit_code = INPUT_ERROR;
    return exit_code;
}
