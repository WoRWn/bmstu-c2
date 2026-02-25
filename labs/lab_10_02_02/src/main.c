#include "defines.h"
#include <stdio.h>
#include "polynomial_io.h"
#include "process.h"
#include <string.h>

#define MODE_LEN 3

static int check_mode(char *mode, modes_t *mode_type);

int main(void)
{
    exit_t exit_code = OK;
    int pol_by_val;
    node_t *pol1 = NULL;
    node_t *pol2 = NULL;
    node_t *pol_res1 = NULL;
    node_t *pol_res2 = NULL;
    char mode[MODE_LEN + 1];
    modes_t mode_type;

    if (fgets(mode, sizeof(mode), stdin) == NULL)
        exit_code = INVALID_MODE_STR;
    else if (!check_mode(mode, &mode_type))
        exit_code = INVALID_MODE_STR;
    else
        exit_code = input_polynomial(&pol1);

    int val;
    if (exit_code == OK)
    {
        if (mode_type == VAL && scanf("%d", &val) != 1)
            exit_code = INVALID_VALUE;
        else if (mode_type == SUM)
            exit_code = input_polynomial(&pol2);
    }

    if (exit_code == OK)
        exit_code = process_pols_op(&pol_res1, &pol_res2, val, &pol_by_val, mode_type, pol1, pol2);

    if (exit_code == OK)
        process_print_res(pol_by_val, pol_res1, pol_res2, mode_type);

    process_free_pols(pol1, pol2, pol_res1, pol_res2);
    return exit_code;
}

static int check_mode(char *mode, modes_t *mode_type)
{
    int is_vaild = 0;
    if (strcmp(mode, "val") == 0)
    {
        is_vaild = 1;
        *mode_type = VAL;
    }
    else if (strcmp(mode, "ddx") == 0)
    {
        is_vaild = 1;
        *mode_type = DDX;
    }
    else if (strcmp(mode, "sum") == 0)
    {
        is_vaild = 1;
        *mode_type = SUM;
    }
    else if (strcmp(mode, "dvd") == 0)
    {
        is_vaild = 1;
        *mode_type = DVD;
    }
    return is_vaild;
}
