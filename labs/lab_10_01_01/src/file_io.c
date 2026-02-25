#include "file_io.h"
#include <stdlib.h>
#include <string.h>
#include "subject.h"

#define BUF_SIZE 8

static exit_t parse_file_subject(FILE *file, subject_t *subject);
static int check_labs_cnt(int labs_cnt);
static exit_t output_file_subject(FILE *file, const subject_t *subject);
static exit_t read_dynamic_line_part(FILE *file, char **line, size_t *total_len, size_t *max_size);

exit_t file_open(FILE **file, const char *filename, const char *mode)
{
    exit_t exit_code = OK;
    if (!filename || !mode || !file)
        exit_code = NULL_PTR_ERR;
    else
    {
        FILE *temp = fopen(filename, mode);
        if (!temp)
            exit_code = FILE_NOT_FOUND_ERR;
        else
            *file = temp;
    }
    return exit_code;
}

exit_t file_close(FILE **file)
{
    exit_t exit_code = OK;
    if (!file)
        exit_code = NULL_PTR_ERR;
    else
        fclose(*file);
    return exit_code;
}

exit_t parse_file_subjects(FILE *file, node_t **head)
{
    exit_t exit_code = OK;
    if (!file || !head)
        exit_code = NULL_PTR_ERR;

    node_t **tail = head;
    while (exit_code == OK)
    {
        subject_t *subject = malloc(sizeof(subject_t));
        if (!subject)
            exit_code = ALLOC_ERR;  
        else
        {
            exit_code = parse_file_subject(file, subject);
            if (exit_code != OK)
                free(subject);
            else
                exit_code = push_subject(tail, subject);
        }
    }  
    if (exit_code == END_OF_FILE)
        exit_code = OK;
    return exit_code;
}

exit_t output_file_subjects(FILE *file, const node_t *head)
{
    exit_t exit_code = OK;
    if (!file || !head)
        exit_code = NULL_PTR_ERR;
    else
    {
        const node_t *cur_node = head;
        while (cur_node)
        {
            output_file_subject(file, (subject_t *) cur_node->data);
            cur_node = cur_node->next;
        }
    }
    return exit_code;
}

static exit_t parse_file_subject(FILE *file, subject_t *subject)
{
    exit_t exit_code = OK;
    if (!file || !subject)
        exit_code = NULL_PTR_ERR;
    else
    {
        subject->name = malloc(BUF_SIZE * sizeof(subject_t));
        if (!subject->name)
            exit_code = ALLOC_ERR;
        else
            subject->name[0] = '\0';
    }

    size_t total_len = 0;
    size_t max_size = BUF_SIZE;
    while (exit_code == OK)
        exit_code = read_dynamic_line_part(file, &subject->name, &total_len, &max_size);

    int labs_cnt;
    if (exit_code == END_OF_LINE)
    {
        exit_code = OK;
        if (fscanf(file, "%d\n", &labs_cnt) != 1)
            exit_code = INVALID_INPUT_ERR;
        else if (!check_labs_cnt(labs_cnt))
            exit_code = INVALID_INPUT_ERR;
    }
    if (exit_code != OK)
    {
        free(subject->name);
        subject->name = NULL;
    }
    return exit_code;
}

static exit_t read_dynamic_line_part(FILE *file, char **line, size_t *total_len, size_t *max_size)
{
    exit_t exit_code = OK;
    if (fgets(*line + *total_len, *max_size - *total_len, file) == NULL)
        exit_code = (feof(file) && *total_len == 0) ? END_OF_FILE : INVALID_INPUT_ERR;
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
            *max_size += BUF_SIZE;
            char *temp = realloc(*line, *max_size * sizeof(char));
            if (!temp)
                exit_code = ALLOC_ERR;
            else
                *line = temp;
        }
    }
    return exit_code;
}

static int check_labs_cnt(int labs_cnt)
{
    return labs_cnt >= 0 && labs_cnt <= MAX_LABS_CNT;
}

static exit_t output_file_subject(FILE *file, const subject_t *subject)
{
    exit_t exit_code = OK;
    if (!file || !subject)
        exit_code = NULL_PTR_ERR;
    else
    {
        fprintf(file, "%s\n", subject->name);
        fprintf(file, "%d\n", subject->labs_cnt);
    }
    return exit_code;
}
