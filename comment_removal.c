#include <stddef.h>
#include "comment_removal.h"

/*
 * Removes // and /* ... * / comments while preserving quoted strings,
 * character constants, and newline positions.
 */
void remove_comments(char *text)
{
    size_t r = 0, w = 0;
    int in_string = 0, in_char = 0, in_line_comment = 0, in_block_comment = 0;
    int escaped = 0;

    while (text[r] != '\0') {
        char c = text[r];
        char next = text[r + 1];

        if (in_line_comment) {
            if (c == '\n') {
                in_line_comment = 0;
                text[w++] = c;
            }
            r++;
            continue;
        }

        if (in_block_comment) {
            if (c == '*' && next == '/') {
                in_block_comment = 0;
                r += 2;
            } else {
                if (c == '\n') text[w++] = '\n';
                r++;
            }
            continue;
        }

        if (in_string) {
            text[w++] = c;
            if (escaped) escaped = 0;
            else if (c == '\\') escaped = 1;
            else if (c == '"') in_string = 0;
            r++;
            continue;
        }

        if (in_char) {
            text[w++] = c;
            if (escaped) escaped = 0;
            else if (c == '\\') escaped = 1;
            else if (c == '\'') in_char = 0;
            r++;
            continue;
        }

        if (c == '"') {
            in_string = 1;
            text[w++] = c;
            r++;
        } else if (c == '\'') {
            in_char = 1;
            text[w++] = c;
            r++;
        } else if (c == '/' && next == '/') {
            in_line_comment = 1;
            r += 2;
        } else if (c == '/' && next == '*') {
            in_block_comment = 1;
            r += 2;
        } else {
            text[w++] = c;
            r++;
        }
    }
    text[w] = '\0';
}
