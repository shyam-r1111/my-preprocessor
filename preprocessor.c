#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "preprocessor.h"
#include "comment_removal.h"
#include "file_inclusion.h"
#include "macro_handler.h"

#define MAX_LINE 4096
#define MAX_DEPTH 20

static int process_source(const char *filename, FILE *out,
                          MacroTable *macros, int depth)
{
    FILE *in;
    char *source;
    long size;
    char *line;
    char *saveptr = NULL;

    if (depth > MAX_DEPTH) {
        fprintf(stderr, "Error: maximum #include depth exceeded at %s\n", filename);
        return 0;
    }

    in = fopen(filename, "rb");
    if (!in) {
        perror(filename);
        return 0;
    }

    if (fseek(in, 0, SEEK_END) != 0) {
        fclose(in);
        return 0;
    }
    size = ftell(in);
    if (size < 0 || fseek(in, 0, SEEK_SET) != 0) {
        fclose(in);
        return 0;
    }

    source = (char *)malloc((size_t)size + 1);
    if (!source) {
        fclose(in);
        fprintf(stderr, "Memory allocation failed.\n");
        return 0;
    }

    if (fread(source, 1, (size_t)size, in) != (size_t)size) {
        free(source);
        fclose(in);
        fprintf(stderr, "Could not read %s completely.\n", filename);
        return 0;
    }
    source[size] = '\0';
    fclose(in);

    remove_comments(source);

    line = strtok_r(source, "\n", &saveptr);
    while (line) {
        char *p = line;
        while (isspace((unsigned char)*p)) p++;

        if (strncmp(p, "#include", 8) == 0 && isspace((unsigned char)p[8])) {
            char include_name[512];
            char resolved[1024];

            if (!parse_include_name(p, include_name, sizeof(include_name))) {
                fprintf(stderr, "Invalid include directive in %s: %s\n", filename, p);
                free(source);
                return 0;
            }
            if (!resolve_include_path(filename, include_name, resolved, sizeof(resolved))) {
                fprintf(stderr, "Include path too long: %s\n", include_name);
                free(source);
                return 0;
            }
            if (!process_source(resolved, out, macros, depth + 1)) {
                free(source);
                return 0;
            }
        } else if (strncmp(p, "#define", 7) == 0 && isspace((unsigned char)p[7])) {
            if (!store_macro(p + 7, macros)) {
                fprintf(stderr, "Invalid or unsupported macro: %s\n", p);
                free(source);
                return 0;
            }
        } else if (*p == '#' && strncmp(p, "#undef", 6) == 0) {
            /* #undef is not required by the assignment; keep it as a directive. */
            fputs(line, out);
            fputc('\n', out);
        } else {
            char expanded[MAX_LINE * 4];
            if (!expand_macros(line, expanded, sizeof(expanded), macros)) {
                fprintf(stderr, "Macro expansion failed for line: %s\n", line);
                free(source);
                return 0;
            }
            fputs(expanded, out);
            fputc('\n', out);
        }

        line = strtok_r(NULL, "\n", &saveptr);
    }

    free(source);
    return 1;
}

int preprocess_file(const char *input_name, const char *output_name)
{
    FILE *out;
    MacroTable macros;

    macro_table_init(&macros);
    out = fopen(output_name, "w");
    if (!out) {
        perror(output_name);
        macro_table_free(&macros);
        return 0;
    }

    if (!process_source(input_name, out, &macros, 0)) {
        fclose(out);
        macro_table_free(&macros);
        remove(output_name);
        return 0;
    }

    fclose(out);
    macro_table_free(&macros);
    return 1;
}
