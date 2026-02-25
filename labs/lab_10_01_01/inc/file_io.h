#ifndef FILE_IO_H
#define FILE_IO_H

#include <stdio.h>
#include "defines.h"

exit_t file_open(FILE **file, const char *filename, const char *mode);
exit_t file_close(FILE **file);
exit_t parse_file_subjects(FILE *file, node_t **head);
exit_t output_file_subjects(FILE *file, const node_t *head);

#endif