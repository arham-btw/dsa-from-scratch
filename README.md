# DSA From Scratch in C

A collection of data structures implemented in C.

## Project layout

- `include/dsa/` contains public headers.
- `src/` contains reusable implementations.
- `binary_search_trees/` and `hashtable/` contain example programs.
- `build/` is created by the Makefile for object files, the library, and executables.

## Build

Run these commands from the project root:

```sh
make          # Build the library and example programs
make library  # Build only build/libdsa.a
make clean    # Remove build/
```

Run an example with `make run-generic-avl`, `make run-int-avl`, `make run-bst`, or `make run-hashmap`.

## Use a data structure

Include its public header in your C file. For example:

```c
#include <dsa/treemap.h>
```

Build the library with `make library`, then link it with your program. For example, from the project root:

```sh
gcc -Iinclude -std=c11 -fsanitize=address,undefined my_program.c build/libdsa.a -o build/my_program
```

Headers declare the interfaces; `build/libdsa.a` supplies the implementations.
