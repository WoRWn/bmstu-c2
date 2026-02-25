#include "file_op.h"

exit_t file_open(FILE **file, const char *filename, const char *flags)
{
    exit_t exit_code = OK;
    *file = fopen(filename, flags);
    if (!*file)
        exit_code = INVALID_FILE;
    return exit_code;
}

exit_t file_close(FILE *file)
{
    exit_t exit_code = OK;
    if (file)
        fclose(file);
    else
        exit_code = INVALID_FILE;
    return exit_code;
}
