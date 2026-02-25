#include "polynomial_op.h"
#include <stdio.h>
#include <stdlib.h>


static exit_t calc_polynomial_len(const node_t *pol, size_t *len);
static exit_t get_polynomial_coeff(const node_t *pol, size_t ind, int *coeff);
static exit_t remove_leading_zeros(node_t **head);

exit_t calc_polynomial_sum(const node_t *pol1, const node_t *pol2, node_t **res_pol)
{
    exit_t exit_code = OK;
    if (!pol1 || !pol2 || !res_pol)
        exit_code = NULL_PTR_ERR;
    else
    {
        size_t len1, len2, max_len;
        exit_code = calc_polynomial_len(pol1, &len1);
        if (exit_code == OK)
            exit_code = calc_polynomial_len(pol2, &len2);
        if (exit_code == OK)
        {
            max_len = (len1 >= len2) ? len1 : len2;
            node_t **cur_node = res_pol;
            for (size_t i = 0; i < max_len && exit_code == OK; i++)
            {
                node_t *new_node = malloc(sizeof(node_t));
                if (!new_node)
                    exit_code = ALLOC_ERR;
                else
                {
                    int res_coeff = 0;
                    int temp;
                    if (i >= max_len - len1)
                    {
                        get_polynomial_coeff(pol1, i - (max_len - len1), &temp);
                        res_coeff += temp;
                    }
                    if (i >= max_len - len2)
                    {
                        get_polynomial_coeff(pol2, i - (max_len - len2), &temp);
                        res_coeff += temp;
                    }

                    new_node->value = res_coeff;
                    new_node->next = NULL;
                    *cur_node = new_node;
                    cur_node = &(*cur_node)->next;
                }
            }
        }
        if (exit_code == OK)
            remove_leading_zeros(res_pol);
    }
    return exit_code;
}

exit_t calc_polynomial_by_value(const node_t *pol, int value, int *res)
{
    exit_t exit_code = OK;
    if (!pol || !res)
        exit_code = NULL_PTR_ERR;
    else
    {
        *res = 0;
        const node_t *cur_node = pol;
        while (cur_node)
        {
            *res = *res * value + cur_node->value;
            cur_node = cur_node->next;
        }
    }
    return exit_code;
}

exit_t calc_polynomial_derivative(const node_t *pol, node_t **der)
{
    exit_t exit_code = OK;
    if (!pol || !der)
        exit_code = NULL_PTR_ERR;
    else
    {
        size_t len;
        exit_code = calc_polynomial_len(pol, &len);
        if (exit_code == OK)
        {
            node_t **cur_node = der;
            for (size_t i = 0; i < len - 1; i++)
            {
                node_t *new_node = malloc(sizeof(node_t));
                if (!new_node)
                    exit_code = ALLOC_ERR;
                else
                {
                    int coeff;
                    get_polynomial_coeff(pol, i, &coeff);
                    new_node->value = coeff * (len - i - 1);
                    new_node->next = NULL;
                    *cur_node = new_node;
                    cur_node = &(*cur_node)->next;
                }
            }
        }
        if (exit_code == OK)
            remove_leading_zeros(der);
    }
    return exit_code;
}

exit_t divide_polynomial_by_power(const node_t *pol, node_t **pol_odd, node_t **pol_even)
{
    exit_t exit_code = OK;
    if (!pol || !pol_odd || !pol_even)
        exit_code = NULL_PTR_ERR;
    else
    {
        size_t len;
        exit_code = calc_polynomial_len(pol, &len);
        if (exit_code == OK)
        {
            node_t **cur_node_odd = pol_odd;
            node_t **cur_node_even = pol_even;
            for (size_t i = 0; i < len; i++)
            {
                node_t *new_node = malloc(sizeof(node_t));
                if (!new_node)
                    exit_code = ALLOC_ERR;
                else
                {
                    int coeff;
                    get_polynomial_coeff(pol, i, &coeff);
                    new_node->value = coeff;
                    new_node->next = NULL;
                    if ((len - i) % 2 != 0)
                    {
                        *cur_node_odd = new_node;
                        cur_node_odd = &(*cur_node_odd)->next;
                    }
                    else
                    {
                        *cur_node_even = new_node;
                        cur_node_even = &(*cur_node_even)->next;
                    }
                }
            }
        }
        if (exit_code == OK)
        {
            remove_leading_zeros(pol_odd);
            remove_leading_zeros(pol_even);
        }
    }
    return exit_code;
}

exit_t free_polynomial(node_t *pol)
{
    exit_t exit_code = OK;
    if (!pol)
        exit_code = NULL_PTR_ERR;
    else
    {
        node_t *cur_node = pol;
        while (cur_node)
        {
            node_t *temp = cur_node->next;
            free(cur_node);
            cur_node = temp;
        }
    }
    return exit_code;
}

static exit_t remove_leading_zeros(node_t **head)
{
    exit_t exit_code = OK;
    if (!head || !*head)
        exit_code = NULL_PTR_ERR;
    else
    {
        node_t *cur_node = *head;
        node_t *first_non_zero = NULL;
        while (cur_node && !first_non_zero)
        {
            if (cur_node->value != 0)
                first_non_zero = cur_node;
            else
                cur_node = cur_node->next;
        }

        if (!first_non_zero)
        {
            free_polynomial(*head);
            node_t *new_node = malloc(sizeof(node_t));
            if (!new_node)
                exit_code = ALLOC_ERR;
            else
            {
                new_node->value = 0;
                new_node->next = NULL;
                *head = new_node;
            }
        }
        else if (first_non_zero != *head)
        {
            free_polynomial(*head);
            *head = first_non_zero;
        }
    }
    return exit_code;
}

static exit_t calc_polynomial_len(const node_t *pol, size_t *len)
{
    exit_t exit_code = OK;
    if (!pol || !len)
        exit_code = NULL_PTR_ERR;
    else
    {
        *len = 0;
        const node_t *cur_node = pol;
        while (cur_node)
        {
            (*len)++;
            cur_node = cur_node->next;
        }
    }
    return exit_code;
}

static exit_t get_polynomial_coeff(const node_t *pol, size_t ind, int *coeff)
{
    exit_t exit_code = OK;
    if (!pol || !coeff)
        exit_code = NULL_PTR_ERR;
    else
    {
        const node_t *temp = pol;
        for (size_t i = 0; i < ind; i++)
            temp = temp->next;
        if (temp)
            *coeff = temp->value;
        else
            exit_code = INVALID_INDEX;
    }
    return exit_code;
}
