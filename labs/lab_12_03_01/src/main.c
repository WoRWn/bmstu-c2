#include "defines.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef DYNAMIC_LOAD
    #include <dlfcn.h>
    #define LIB_PATH "./out/libarr.so"
    
    static exit_t (*count_nums_ptr)(FILE *, size_t *) = NULL;
    static exit_t (*input_arr_ptr)(FILE *, int *, int *) = NULL;
    static exit_t (*filter_arr_ptr)(const int *, const int *, int **, int **) = NULL;
    static exit_t (*output_arr_ptr)(FILE *, const int *, const int *) = NULL;
    static void (*mysort_ptr)(void *, size_t, size_t, int (*compare)(const void *, const void *)) = NULL;
    static exit_t (*file_open_ptr)(FILE **, const char *, const char *) = NULL;
    static void (*file_close_ptr)(FILE *) = NULL;

    #define COUNT_NUMS count_nums_ptr
    #define INPUT_ARR input_arr_ptr
    #define FILTER_ARR filter_arr_ptr
    #define MYSORT mysort_ptr
    #define OUTPUT_ARR output_arr_ptr
    #define FILE_OPEN file_open_ptr
    #define FILE_CLOSE file_close_ptr

    static exit_t load_dyn_lib(void **lib_handle)
    {
        exit_t exit_code = OK;
        
        *lib_handle = dlopen(LIB_PATH, RTLD_NOW);
        if (!*lib_handle)
            exit_code = DL_LOAD_ERR;
        
        if (exit_code == OK)
        {
            void *tmp;
            tmp = dlsym(*lib_handle, "count_nums");
            memcpy(&count_nums_ptr, &tmp, sizeof(count_nums_ptr));
            
            tmp = dlsym(*lib_handle, "input_arr");
            memcpy(&input_arr_ptr, &tmp, sizeof(input_arr_ptr));
            
            tmp = dlsym(*lib_handle, "output_arr");
            memcpy(&output_arr_ptr, &tmp, sizeof(output_arr_ptr));
            
            tmp = dlsym(*lib_handle, "filter_arr");
            memcpy(&filter_arr_ptr, &tmp, sizeof(filter_arr_ptr));
            
            tmp = dlsym(*lib_handle, "mysort");
            memcpy(&mysort_ptr, &tmp, sizeof(mysort_ptr));
            
            tmp = dlsym(*lib_handle, "file_open");
            memcpy(&file_open_ptr, &tmp, sizeof(file_open_ptr));
            
            tmp = dlsym(*lib_handle, "file_close");
            memcpy(&file_close_ptr, &tmp, sizeof(file_close_ptr));
            
            if (dlerror() != NULL)
                exit_code = DL_SYM_ERR;
        }
        return exit_code;
    }

#else
    #include "arr.h"
    #include "file_op.h"
    #define COUNT_NUMS count_nums
    #define INPUT_ARR input_arr
    #define OUTPUT_ARR output_arr
    #define FILTER_ARR filter_arr
    #define MYSORT mysort
    #define FILE_OPEN file_open
    #define FILE_CLOSE file_close
#endif  

static exit_t parse_args(char **input_filename, char **output_filename, int argc, char **argv);
static int compare_int(const void *num1, const void *num2);

int main(int argc, char **argv)
{
    exit_t exit_code = OK;
    char *input_filename = NULL;
    char *output_filename = NULL;

#ifdef DYNAMIC_LOAD
    static void *lib_handle = NULL;
    exit_code = load_dyn_lib(&lib_handle);
#endif

    if (exit_code == OK)
        exit_code = parse_args(&input_filename, &output_filename, argc, argv);

    FILE *input_file = NULL;
    FILE *output_file = NULL;
    size_t num_cnt = 0;
    if (exit_code == OK)
    {
        exit_code = FILE_OPEN(&input_file, input_filename, "rt");
        if (exit_code == OK)
            exit_code = COUNT_NUMS(input_file, &num_cnt);
    }

    int *arr = NULL;
    if (exit_code == OK)
    {
        arr = malloc(num_cnt * sizeof(int));
        if (!arr)
            exit_code = ALLOC_ERR;
    }

    int *pb = arr;
    int *pe = arr + num_cnt;
    if (exit_code == OK)
    {
        fseek(input_file, 0, SEEK_SET);
        exit_code = INPUT_ARR(input_file, pb, pe);
    }

    int *pb_dst = NULL;
    int *pe_dst = NULL;
    if (exit_code == OK && argc == 4)
    {
        exit_code = FILTER_ARR(pb, pe, &pb_dst, &pe_dst);
        if (pb_dst)
        {
            pb = pb_dst;
            pe = pe_dst;
        }
    }

    if (exit_code == OK)
    {
        MYSORT(pb, pe - pb, sizeof(int), compare_int);
        exit_code = FILE_OPEN(&output_file, output_filename, "wt");
        if (exit_code == OK)
            exit_code = OUTPUT_ARR(output_file, pb, pe);
    }

    if (pb_dst)
        free(pb_dst);
    if (arr)
        free(arr);
    FILE_CLOSE(input_file);
    FILE_CLOSE(output_file);

#ifdef DYNAMIC_LOAD
    if (lib_handle)
        dlclose(lib_handle);
#endif

    return exit_code;
}

static exit_t parse_args(char **input_filename, char **output_filename, int argc, char **argv)
{
    exit_t exit_code = OK;
    if (argc == 3 || (argc == 4 && strcmp(argv[3], "f") == 0))
    {
        *input_filename = argv[1];
        *output_filename = argv[2];
    }
    else
        exit_code = INVALID_ARGS;
    return exit_code;
}

static int compare_int(const void *num1, const void *num2)
{
    return *(int *)num1 - *(int *)num2;
}
