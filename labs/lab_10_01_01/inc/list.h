#ifndef LIST_H
#define LIST_H

void *pop_front(node_t **head);
void *pop_back(node_t **head);
exit_t copy(const node_t *head, node_t **new_head);
node_t *sort(node_t *head, int (*comparator)(const void *, const void *));
exit_t free_list(node_t **head);
void sorted_insert(node_t **head, node_t *element, int (*comparator)(const void *, const void *));

#endif
