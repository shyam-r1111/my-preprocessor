#include <stdio.h>
#include <string.h>
#include "file_inclusion.h"

int parse_include_name(const char *line, char *name, size_t name_size)
{
    const char *start = strchr(line, '<');
    char closing = '>';

    if (!start) {
        start = strchr(line, '"');
        closing = '"';
    }
    if (!start) return 0;

    start++;
    {
        const char *end = strchr(start, closing);
        size_t len;
        if (!end) return 0;
        len = (size_t)(end - start);
        if (len == 0 || len >= name_size) return 0;
        memcpy(name, start, len);
        name[len] = '\0';
    }
    return 1;
}

int resolve_include_path(const char *current_file, const char *include_name,
                         char *resolved, size_t resolved_size)
{
    const char *slash1 = strrchr(current_file, '/');
    const char *slash2 = strrchr(current_file, '\\');
    const char *slash = slash1;
    size_t directory_len;

    if (!slash || (slash2 && slash2 > slash)) slash = slash2;

    if (!slash) {
        if (snprintf(resolved, resolved_size, "%s", include_name) >= (int)resolved_size)
            return 0;
    } else {
        directory_len = (size_t)(slash - current_file + 1);
        if (directory_len + strlen(include_name) + 1 > resolved_size) return 0;
        memcpy(resolved, current_file, directory_len);
        strcpy(resolved + directory_len, include_name);
    }

    /* If the relative-to-current-file path does not exist, try the given name. */
    {
        FILE *test = fopen(resolved, "r");
        if (test) {
            fclose(test);
            return 1;
        }
        if (strcmp(resolved, include_name) != 0) {
            test = fopen(include_name, "r");
            if (test) {
                fclose(test);
                if (snprintf(resolved, resolved_size, "%s", include_name) >= (int)resolved_size)
                    return 0;
                return 1;
            }
        }
    }
    return 1; /* The caller will report the fopen error with the resolved path. */
}
