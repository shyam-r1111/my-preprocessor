# Mini C Preprocessor Project

## Features
- Removes `//` and `/* ... */` comments while preserving strings and newlines.
- Expands local `#include "file.h"` and `#include <file.h>` files.
- Supports object-like macros and simple function-like macros.
- Creates an output file with the `.i` extension.
- Uses separate C/header files and a Makefile.

## Build
Open a terminal in this folder and run:

```sh
make
```

This creates the executable `mypreprocessor`.

## Run
```sh
./mypreprocessor inputfile.c
```

On Windows with MSYS2:
```sh
./mypreprocessor.exe inputfile.c
```

The output will be `inputfile.i`.

## Clean build files
```sh
make clean
```

## Notes / scope
This is an educational mini-preprocessor, not a complete replacement for the C compiler preprocessor. Include paths are searched relative to the including file and then relative to the current working directory. Function-like macro argument parsing supports ordinary comma-separated arguments and nested parentheses, but does not implement every rule of the ISO C preprocessor (such as stringification, token pasting, variadic macros, conditional compilation, or full token-aware expansion inside string literals).
