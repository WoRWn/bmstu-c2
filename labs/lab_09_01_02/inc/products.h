#ifndef PRODUCTS_H
#define PRODUCTS_H
#include "defines.h"
#include <stdio.h>

exit_t read_products(FILE *file, product_t **products, size_t *products_cnt);
exit_t sort_products(product_t *products, size_t products_cnt);
exit_t print_products(const product_t *products, size_t products_cnt);
exit_t filter_products(product_t *products, size_t *products_cnt, char *filter);
exit_t free_products(product_t *products, size_t products_cnt);

#endif
