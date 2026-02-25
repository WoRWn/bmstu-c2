#include <stdio.h>
#include "subject.h"
#include <stdlib.h>

int compare_subjects(const void *subject1, const void *subject2)
{
    return ((subject_t *)subject1)->labs_cnt - ((subject_t *)subject2)->labs_cnt;
}

void free_subjects(node_t *head)
{
    node_t *cur_node = head;
    while (cur_node)
        free(cur_node->data);
}

exit_t push_subject(node_t **tail, subject_t *subject)
{
    exit_t exit_code = OK;
    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node)
    {   
        free(subject);
        exit_code = ALLOC_ERR;
    }
    else
    {
        new_node->data = subject;
        new_node->next = NULL;;
        *tail = new_node;
        tail = &new_node->next;
    }
    return exit_code;
}