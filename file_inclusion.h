#ifndef FILE_INCLUSION_H
#define FILE_INCLUSION_H

#include <stddef.h>

int parse_include_name(const char *line, char *name, size_t name_size);
int resolve_include_path(const char *current_file, const char *include_name,
                         char *resolved, size_t resolved_size);

#endif
