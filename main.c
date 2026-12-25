#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "preprocessor.h"

int main(int argc, char *argv[])
{
    char output_name[512];
    size_t len;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s inputfile.c\n", argv[0]);
        return 1;
    }

    len = strlen(argv[1]);
    if (len >= sizeof(output_name) - 3) {
        fprintf(stderr, "Input filename is too long.\n");
        return 1;
    }

    strcpy(output_name, argv[1]);
    if (len >= 2 && strcmp(output_name + len - 2, ".c") == 0) {
        strcpy(output_name + len - 2, ".i");
    } else {
        strcat(output_name, ".i");
    }

    if (!preprocess_file(argv[1], output_name)) {
        fprintf(stderr, "Preprocessing failed.\n");
        return 1;
    }

    printf("Preprocessing completed. Output: %s\n", output_name);
    return 0;
}
