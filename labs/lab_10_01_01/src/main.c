#include <stdio.h>
#include "defines.h"
#include "list.h"
#include <string.h>
#include "file_io.h"
#include <stdlib.h>
#include "subject.h"
typedef struct
{
    char *src_filename;
    char *dst_filename;
    char *mode;
} file_processing_t;

static exit_t parse_args(char **argv, int argc, file_processing_t *file_proc);
static int check_mode(int argc, const char *mode);
static exit_t process_mode(FILE *file, node_t **head, node_t **copied_head, char *mode);

int main(int argc, char **argv)
{
    exit_t exit_code = OK;
    file_processing_t file_proc = { NULL, NULL, NULL };
    exit_code = parse_args(argv, argc, &file_proc);

    FILE *file = NULL;
    if (exit_code == OK)
        exit_code = file_open(&file, file_proc.src_filename, "rt");

    node_t *head = NULL;
    node_t *copied_head = NULL;
    if (exit_code == OK)
    {
        exit_code = parse_file_subjects(file, &head);
        if (exit_code == OK)
            exit_code = process_mode(file, &head, &copied_head, file_proc.mode);
    }
    if (file)
    {
        file_close(&file);
        file = NULL;
    }
        
    FILE *dst_file = NULL;
    if (exit_code == OK)
    {
        if (strcmp(file_proc.mode, "c") == 0)
        {
            exit_code = file_open(&dst_file, file_proc.src_filename, "wt");
            if (exit_code == OK)
                exit_code = output_file_subjects(dst_file, copied_head);
        }
        else
        {
            exit_code = file_open(&file, file_proc.src_filename, "wt");
            if (exit_code == OK)
                exit_code = output_file_subjects(file, head); 
        }
    }
    if (file)
        fclose(file);
    if (dst_file)
        fclose(dst_file);
    free_subjects(head);
    free_list(&head);
    free_list(&copied_head);
    return exit_code;
}

static exit_t parse_args(char **argv, int argc, file_processing_t *file_proc)
{
    exit_t exit_code = OK;
    if (argc != 3 && argc != 4)
        exit_code = INVALID_ARGS_CNT_ERR;
    else if (!check_mode(argc, argv[1]))
        exit_code = INVALID_MODE_ERR;
    else
    {   
        file_proc->mode = argv[1];
        file_proc->src_filename = argv[2];
        if (argc == 4)
            file_proc->dst_filename = argv[3];        
    }
    return exit_code;
}

static int check_mode(int argc, const char *mode)
{
    int is_valid = 0;
    if (argc == 3 && (strcmp(mode, "pf") == 0 || strcmp(mode, "pb") == 0 || strcmp(mode, "s") == 0))
        is_valid = 1;
    else if (argc == 4 && strcmp(mode, "c") == 0)
        is_valid = 1;
    return is_valid;
}

static exit_t process_mode(FILE *file, node_t **head, node_t **copied_head, char *mode)
{
    exit_t exit_code = OK;
    if (!file || !head || !mode)
        exit_code = NULL_PTR_ERR;
    else
    {
        if (strcmp(mode, "pf") == 0)
            pop_front(head);
        else if (strcmp(mode, "pb") == 0)
            pop_back(head);
        else if (strcmp(mode, "c") == 0)
            exit_code = copy(*head, copied_head);
        else if (strcmp(mode, "s") == 0)
        {
            node_t *new_head = sort(*head, compare_subjects);
            *head = new_head;
        }   
    }
    return exit_code;
}
