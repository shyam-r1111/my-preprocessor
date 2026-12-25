#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "macro_handler.h"

void macro_table_init(MacroTable *table) { table->count = 0; }
void macro_table_free(MacroTable *table) { (void)table; }

static int is_name_char(int c) { return isalnum((unsigned char)c) || c == '_'; }

static int find_macro(const MacroTable *table, const char *name)
{
    int i;
    for (i = 0; i < table->count; i++)
        if (strcmp(table->items[i].name, name) == 0) return i;
    return -1;
}

int store_macro(const char *definition, MacroTable *table)
{
    const char *p = definition;
    Macro macro;
    size_t n;
    int existing;

    memset(&macro, 0, sizeof(macro));
    while (isspace((unsigned char)*p)) p++;
    n = 0;
    while (is_name_char((unsigned char)*p)) {
        if (n + 1 >= sizeof(macro.name)) return 0;
        macro.name[n++] = *p++;
    }
    if (n == 0) return 0;

    /* No whitespace is allowed between the name and '(' for function macros. */
    if (*p == '(') {
        macro.is_function = 1;
        p++;
        while (*p && *p != ')') {
            char arg[MACRO_NAME_SIZE];
            size_t a = 0;
            while (isspace((unsigned char)*p)) p++;
            while (is_name_char((unsigned char)*p)) {
                if (a + 1 >= sizeof(arg)) return 0;
                arg[a++] = *p++;
            }
            if (a == 0 || macro.arg_count >= MACRO_ARGS) return 0;
            arg[a] = '\0';
            strcpy(macro.args[macro.arg_count++], arg);
            while (isspace((unsigned char)*p)) p++;
            if (*p == ',') p++;
            else if (*p != ')') return 0;
        }
        if (*p != ')') return 0;
        p++;
    }

    while (isspace((unsigned char)*p)) p++;
    if (strlen(p) >= sizeof(macro.value)) return 0;
    strcpy(macro.value, p);
    n = strlen(macro.value);
    while (n > 0 && (macro.value[n - 1] == '\n' || macro.value[n - 1] == '\r' ||
                     isspace((unsigned char)macro.value[n - 1])))
        macro.value[--n] = '\0';

    existing = find_macro(table, macro.name);
    if (existing >= 0) table->items[existing] = macro;
    else {
        if (table->count >= MAX_MACROS) return 0;
        table->items[table->count++] = macro;
    }
    return 1;
}

static int append_text(char *out, size_t cap, size_t *used, const char *s, size_t len)
{
    if (*used + len + 1 > cap) return 0;
    memcpy(out + *used, s, len);
    *used += len;
    out[*used] = '\0';
    return 1;
}

static int expand_once(const char *input, char *output, size_t cap,
                       const MacroTable *table)
{
    size_t i = 0, used = 0;
    output[0] = '\0';

    while (input[i]) {
        if (isalpha((unsigned char)input[i]) || input[i] == '_') {
            char token[MACRO_NAME_SIZE];
            size_t start = i, n = 0;
            int idx;
            while (is_name_char((unsigned char)input[i])) {
                if (n + 1 < sizeof(token)) token[n++] = input[i];
                i++;
            }
            token[n] = '\0';
            idx = find_macro(table, token);

            if (idx >= 0 && !table->items[idx].is_function) {
                if (!append_text(output, cap, &used, table->items[idx].value,
                                 strlen(table->items[idx].value))) return 0;
            } else if (idx >= 0 && table->items[idx].is_function) {
                size_t j = i;
                while (isspace((unsigned char)input[j])) j++;
                if (input[j] != '(') {
                    if (!append_text(output, cap, &used, input + start, i - start)) return 0;
                } else {
                    char actual[MACRO_ARGS][MACRO_VALUE_SIZE];
                    int count = 0, level = 0;
                    size_t astart;
                    j++;
                    astart = j;
                    while (1) {
                        char c = input[j];
                        if (c == '(') level++;
                        if (c == ')' && level > 0) level--;
                        if ((c == ',' && level == 0) || (c == ')' && level == 0) || c == '\0') {
                            size_t alen = j - astart;
                            while (alen > 0 && isspace((unsigned char)input[astart])) {
                                astart++; alen--;
                            }
                            while (alen > 0 && isspace((unsigned char)input[astart + alen - 1])) alen--;
                            if (count >= MACRO_ARGS || alen >= sizeof(actual[0])) return 0;
                            memcpy(actual[count], input + astart, alen);
                            actual[count][alen] = '\0';
                            count++;
                            if (c == ')') break;
                            if (c == '\0') return 0;
                            astart = j + 1;
                        }
                        j++;
                    }

                    if (count != table->items[idx].arg_count) return 0;

                    /* Substitute formal argument names in the macro replacement text. */
                    {
                        const char *v = table->items[idx].value;
                        size_t k = 0;
                        while (v[k]) {
                            if (isalpha((unsigned char)v[k]) || v[k] == '_') {
                                char word[MACRO_NAME_SIZE];
                                size_t wn = 0;
                                int a;
                                while (is_name_char((unsigned char)v[k])) {
                                    if (wn + 1 < sizeof(word)) word[wn++] = v[k];
                                    k++;
                                }
                                word[wn] = '\0';
                                for (a = 0; a < count; a++) {
                                    if (strcmp(word, table->items[idx].args[a]) == 0) break;
                                }
                                if (a < count) {
                                    if (!append_text(output, cap, &used, actual[a], strlen(actual[a]))) return 0;
                                } else if (!append_text(output, cap, &used, word, strlen(word))) return 0;
                            } else {
                                if (!append_text(output, cap, &used, v + k, 1)) return 0;
                                k++;
                            }
                        }
                    }
                    i = j + 1;
                }
            } else {
                if (!append_text(output, cap, &used, input + start, i - start)) return 0;
            }
        } else {
            if (!append_text(output, cap, &used, input + i, 1)) return 0;
            i++;
        }
    }
    return 1;
}

int expand_macros(const char *input, char *output, size_t output_size,
                  const MacroTable *table)
{
    char first[16384], second[16384];
    int pass;

    if (strlen(input) >= sizeof(first)) return 0;
    strcpy(first, input);

    /* Multiple passes allow one macro's value to refer to another macro. */
    for (pass = 0; pass < 5; pass++) {
        if (!expand_once(first, second, sizeof(second), table)) return 0;
        if (strcmp(first, second) == 0) break;
        strcpy(first, second);
    }

    if (strlen(first) + 1 > output_size) return 0;
    strcpy(output, first);
    return 1;
}
