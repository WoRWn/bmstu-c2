#include "arr.h"

static int is_prime_num(int num);

exit_t create_prime_arr(int *arr, size_t size)
{
    exit_t exit_code = OK;
    if (!arr)
        exit_code = INVALID_PARAM;
    else
    {
        int cur_prime = 2;
        for (size_t i = 0; i < size; i++)
        {
            while (!is_prime_num(cur_prime))
                cur_prime++;
            arr[i] = cur_prime;  
            cur_prime++;  
        }  
    }
    return exit_code;
}

exit_t add_arr_num_after_evens(int *src, size_t src_size, int num, int *dst)
{
    exit_t exit_code = OK;
    if (!src || !dst)
        exit_code = INVALID_PARAM;
    else
    {
        size_t new_size = 0;
        for (size_t i = 0; i < src_size; i++)
        {
            dst[new_size++] = src[i];  
            if (src[i] % 2 == 0)
                dst[new_size++] = num;
        }
    }
    return exit_code;
}

size_t calc_req_arr_size_after_evens(int *arr, size_t size)
{
    size_t req_size = size;
    for (size_t i = 0; i < size; i++)
        if (arr[i] % 2 == 0)
            req_size++;
    return req_size;
}

static int is_prime_num(int num)
{
    int is_prime = 1;
    if (num < 2)  
        is_prime = 0;
    for (int i = 2; i * i <= num && is_prime; i++)  
        if (num % i == 0)
            is_prime = 0;
    return is_prime;
}