#ifndef FILE_OP_H
#define FILE_OP_H

#include "defines.h"
#include <stdio.h>

exit_t file_open(FILE **file, const char *filename, const char *flags);
exit_t file_close(FILE *file);

#endif
