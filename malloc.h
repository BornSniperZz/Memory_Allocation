//
// Created by mannl on 2/27/2026.
//

#ifndef MEMORY_ALLOCATION_MALLOC_H
#define MEMORY_ALLOCATION_MALLOC_H

#include <stddef.h>  // for size_t
#include <stdbool.h> // for bool

typedef struct memory_block {
    size_t size;
    bool free;
    struct memory_block* next;
    struct memory_block* prev;
} memory_block;

// Public API
void* my_malloc(size_t size);
void my_free(void* ptr);
void print_out_heap();

#endif //MEMORY_ALLOCATION_MALLOC_H