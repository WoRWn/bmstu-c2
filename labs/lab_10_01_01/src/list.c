#include "defines.h"
#include "list.h"
#include <stdio.h>
#include <stdlib.h>

void *pop_front(node_t **head)
{
    void *head_data;
    if (head == NULL || *head == NULL)
        head_data = NULL;
    else
    {
        head_data = (*head)->data;
        node_t *new_head = (*head)->next;
        free(*head);
        *head = new_head;
    }
    return head_data;
}

void *pop_back(node_t **head)
{
    void *tail_data;
    if (head == NULL || *head == NULL)
        tail_data = NULL;
    else
    {
        if ((*head)->next == NULL)
        {
            tail_data = (*head)->data;
            free(*head);
            *head = NULL;
        }
        else
        {
            node_t *new_tail = *head;
            node_t *tail = (*head)->next;
            while (tail->next)
            {
                new_tail = tail;
                tail = tail->next;
            }
            tail_data = tail->data;
            free(tail);
            new_tail->next = NULL;                
        }
    }
    return tail_data;
}

exit_t copy(const node_t *head, node_t **new_head)
{
    exit_t exit_code = OK;
    node_t *parent = NULL;
    if (head == NULL || new_head == NULL)
        exit_code = NULL_PTR_ERR;
    else
    {
        parent = malloc(sizeof(node_t));
        if (!parent)
            exit_code = ALLOC_ERR;
    }
    if (exit_code == OK)
    {
        const node_t *cur_node = head;
        *new_head = parent;
        
        parent->data = cur_node->data;
        parent->next = NULL;
        cur_node = cur_node->next;

        node_t *new_node = NULL;
        while (exit_code == OK && cur_node)
        {
            new_node = malloc(sizeof(node_t));
            if (!new_node)
                exit_code = ALLOC_ERR;
            else
            {
                new_node->data = cur_node->data;
                new_node->next = NULL;
                parent->next = new_node;
                parent = parent->next;
                cur_node = cur_node->next;
            }
        }
    }   
    return exit_code;
}

node_t *sort(node_t *head, int (*comparator)(const void *, const void *))
{
    node_t *new_head = NULL;
    if (head != NULL)
    {
        node_t *unsorted_part_head = head->next;
        head->next = NULL;
        new_head = head;
        while (unsorted_part_head)
        {
            node_t *cur_node = unsorted_part_head;
            unsorted_part_head = unsorted_part_head->next;
            sorted_insert(&new_head, cur_node, comparator);
        }
    }
    return new_head;
}

exit_t free_list(node_t **head)
{
    exit_t exit_code = OK;
    if (!head)
        exit_code = NULL_PTR_ERR;
    else
    {
        node_t *cur_node = *head;
        while (cur_node)
        {
            node_t *next_node = cur_node->next;
            free(cur_node);
            cur_node = next_node;
        }
        *head = NULL;
    }
    return exit_code;
}

void sorted_insert(node_t **head, node_t *element, int (*comparator)(const void *, const void *))
{
    if (head == NULL || element == NULL || comparator == NULL)
        return;
    if (*head == NULL || comparator(element->data, (*head)->data) <= 0)
    {
        element->next = *head;
        *head = element;
    }
    else
    {
        node_t *cur_node = *head;
        while (cur_node->next && comparator(element->data, cur_node->next->data) > 0)
            cur_node = cur_node->next;
        element->next = cur_node->next;
        cur_node->next = element;
    }
}