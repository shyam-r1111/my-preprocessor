#ifndef MACRO_HANDLER_H
#define MACRO_HANDLER_H

#include <stddef.h>

#define MAX_MACROS 100
#define MACRO_NAME_SIZE 128
#define MACRO_VALUE_SIZE 1024
#define MACRO_ARGS 10

typedef struct {
    char name[MACRO_NAME_SIZE];
    char value[MACRO_VALUE_SIZE];
    int is_function;
    int arg_count;
    char args[MACRO_ARGS][MACRO_NAME_SIZE];
} Macro;

typedef struct {
    Macro items[MAX_MACROS];
    int count;
} MacroTable;

void macro_table_init(MacroTable *table);
void macro_table_free(MacroTable *table);
int store_macro(const char *definition, MacroTable *table);
int expand_macros(const char *input, char *output, size_t output_size,
                  const MacroTable *table);

#endif
