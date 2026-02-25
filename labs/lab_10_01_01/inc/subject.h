#ifndef SUBJECT_H
#define SUBJECT_H

#include "defines.h"

int compare_subjects(const void *subject1, const void *subject2);
void free_subjects(node_t *head);
exit_t push_subject(node_t **tail, subject_t *subject);

#endif
