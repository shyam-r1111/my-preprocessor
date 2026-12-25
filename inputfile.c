#include "sample.h"
#include <stdio.h>

// This is a single-line comment
#define PI 3.14
#define SQUARE(x) ((x) * (x))

int main(void)
{
    int number = LIMIT;
    int square = SQUARE(5);
    int cube = CUBE(3);
    double pi = PI;

    /* This is a
       multi-line comment. */
    printf("Number=%d, square=%d, cube=%d, pi=%f\n",
           number, square, cube, pi);
    return 0;
}
