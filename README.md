## my-malloc
A custom implementation of `malloc` and `free` in C, built from scratch without the use of glibc's allocator.

### Overview
This project implements a dynamic memory allocator using a best-fit selection policy. Memory is requested from the OS via `sbrk()` (for Linux systems) or `VirtualAlloc()` (for Windows systems) and is managed through a block header structure that tracks allocation state, block size, and block pointers.

### Build & Run
```
gcc -o my_malloc malloc.c testing.c && ./my_malloc
```
Or if using Make:
```
make && ./my_malloc
```

> **Windows:** Uncomment `#include <windows.h>` and the `VirtualAlloc()` block in `malloc.c`, and comment out `#define _GNU_SOURCE`, `#include <unistd.h>`, and the `sbrk()` block.

### Project Structure
- `malloc.h` – block structure definitions and function declarations
- `malloc.c` – allocator implementation
- `testing.c` – test cases

### Features
- `malloc` – allocates a block of at least the requested size
- `free` – releases a block and coalesces adjacent free blocks

### Future Work
- Heap integrity checking
- `calloc` and `realloc` implementation