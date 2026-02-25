#include <stdio.h>
#include "polynomial_io.h"
#include <stdlib.h>

static exit_t input_polynomial_coeff(node_t **cur_node);

exit_t input_polynomial(node_t **pol)
{
    exit_t exit_code = OK;
    if (!pol)
        exit_code = NULL_PTR_ERR;
    else
    {
        int cnt;
        if (scanf("%d", &cnt) != 1 || cnt <= 0)
            exit_code = INVALID_COEFF_CNT;
        else
        {
            node_t **cur_node = pol;
            for (size_t i = 0; i < (size_t)cnt && exit_code == OK; i++)
            {
                exit_code = input_polynomial_coeff(cur_node);
                if (exit_code == OK)
                    cur_node = &(*cur_node)->next;
            }
        }
    }
    return exit_code;
}


exit_t print_polynomial(const node_t *pol)
{
    exit_t exit_code = OK;
    if (!pol)
        exit_code = NULL_PTR_ERR;
    else
    {
        const node_t *cur_node = pol;
        while (cur_node)
        {
            printf("%d ", cur_node->value);
            cur_node = cur_node->next;
        }
        printf("L\n");
    }
    return exit_code;
}

static exit_t input_polynomial_coeff(node_t **cur_node)
{
    exit_t exit_code = OK;
    if (!cur_node)
        exit_code = NULL_PTR_ERR;
    else
    {
        int coeff;
        node_t *new_node = malloc(sizeof(node_t));
        if (!new_node)
            exit_code = ALLOC_ERR;
        else if (scanf("%d", &coeff) != 1)
        {
            free(new_node);
            exit_code = INVALID_COEFF;
        }
        else
        {
            new_node->value = coeff;
            new_node->next = NULL;
            *cur_node = new_node;
        }
    }
    return exit_code;
}
