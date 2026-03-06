#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
#include <stdbool.h>
#include <windows.h>

// Macros for keeping track of proper sizing
    // Use macros for compile-time constants...
        // All instances of these macros get replaced with values at compile-time
#define ALIGNMENT_SIZE 8
#define MIN_PAYLOAD ALIGNMENT_SIZE
#define MIN_BLOCK_SIZE (sizeof(memory_block) + MIN_PAYLOAD)

// The memory_block struct is basically just a header...
// The actual user data follows directly after
// [ HEADER ][ USER DATA ]
typedef struct memory_block{
    size_t size;               // the size of usable bytes in the block
    bool free;                 // boolean flag to check if the block is free
    struct memory_block* next; // pointer to the next "block" of memory
    struct memory_block* prev; // pointer to the previous "block" of memory
} memory_block;

// Let C know these functions exist somewhere in the code...
memory_block* extend_heap_memory(size_t size);
memory_block* find_best_fit_memory_block(size_t size);
memory_block* coalesce_blocks(memory_block* block);
memory_block* split_block(memory_block* block, size_t requested_size);
void print_current_block(memory_block* current);
void print_out_heap();

// Global pointer to the head of the heap
    // Use global variables for runtime state...
    // "static" limits their scope to the file
static memory_block* GLOBAL_HEAP_HEAD = NULL;
static memory_block* GLOBAL_HEAP_TAIL = NULL;

// Malloc Steps:
    // Align size
    // Search heap for best-fit block
    // Split if necessary
    // Extend heap if needed
    // Return pointer to user memory
void * my_malloc(size_t size) {
    // if the size is == 0, allocate nothing
    // size_t is an UNSIGNED integer
    if (size == 0) {
        return NULL;
    }
    printf("Initial size: %zu\n", size);

    // Round up the size to a multiple of size specified with "alignment_size"
    size_t rounded_size = (size + (ALIGNMENT_SIZE - 1)) & ~(ALIGNMENT_SIZE - 1);
    printf("Rounded size: %zu\n", rounded_size);

    // Check if the heap is empty, if so, allocate memory to it.
    if (GLOBAL_HEAP_HEAD == NULL) {
        // Ask the OS for a new block of system memory
        memory_block* new_block = extend_heap_memory(rounded_size);

        // Check if the new block is valid
        if (new_block == NULL) {
            return NULL;
        }

        // Update the heap head and return the block
        GLOBAL_HEAP_HEAD = new_block;
        GLOBAL_HEAP_TAIL = GLOBAL_HEAP_HEAD;
        new_block->free = false;
        return (void*)(new_block + 1);
    }

    // Find the best fit memory block for the rounded_size
    memory_block* best_fit = find_best_fit_memory_block(rounded_size);
    if (best_fit == NULL) {
        // If there is no best fit block, allocate a new block
        memory_block* new_block = extend_heap_memory(rounded_size);

        if (new_block == NULL) {
            return NULL;
        }

        best_fit = new_block;
    }

    // Check if the current best_fit payload size have room for what the user allocated + the minimum block size
    if (best_fit->size >= rounded_size + MIN_BLOCK_SIZE) {
        best_fit = split_block(best_fit, rounded_size);
    }

    // Mark the best fitting memory block as "used"
    best_fit->free = false;

    // printf("Heap after allocation: \n");
    // print_out_heap();

    // Return the data portion of memory to the user
        // block pointer -> points to metadata
        // block pointer + 1 -> points to user memory
    return (void*)(best_fit + 1);
}

void my_free(void *block_ptr) {
    if (block_ptr == NULL) {
        return;
    }

    // Move from user data to the block header
    memory_block *block = (memory_block*)block_ptr - 1;

    // Check if the block is already free, preventing double freeing
    if (block->free) {
        return;
    }

    // Mark the block as free
    block->free = true;

    // Coalesce any immediate neighbors that are free
    block = coalesce_blocks(block);
}

// -------------------------------------
//           HELPER FUNCTIONS
// -------------------------------------

memory_block* extend_heap_memory(size_t size) {
    // Figure out how much to request (user data size + header size)
    size_t memory_size_to_request = sizeof(memory_block) + size;

    // Request that amount of memory from the OS
    void* memory = VirtualAlloc(NULL, memory_size_to_request, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (memory == NULL) {
        return NULL;
    }

    // Cast the OS memory block to a memory block instance
    memory_block* new_block = (memory_block*)memory;

    // Initalize the memory block
    new_block->size = size;
    new_block->free = true;
    new_block->next = NULL;
    new_block->prev = NULL;

    // IMPORTANT FIX
    if (GLOBAL_HEAP_TAIL != NULL) {
        GLOBAL_HEAP_TAIL->next = new_block;
        new_block->prev = GLOBAL_HEAP_TAIL;
    } else {
        GLOBAL_HEAP_HEAD = new_block;
    }

    GLOBAL_HEAP_TAIL = new_block;
}

memory_block* find_best_fit_memory_block(size_t size) {
    memory_block *current = GLOBAL_HEAP_HEAD;
    memory_block *best_fit = NULL;
    while (current != NULL) {
        // print_current_block(current);

        // Check if current blocks is free and its size is big enough for the requested size
        if (current->free && current->size >= size) {
            // If the best fit block is null but the current block can fit the requested size, assign it
            if (best_fit == NULL) {
                best_fit = current;
            } else if (current->size < best_fit->size) {
                // Check if the current blocks size is smaller than the best fits block size
                // (Meaning this current block is smaller and can fit the requested size)
                best_fit = current;
            }
        }
        // Go to the next memory block
        current = current->next;
    }
    return best_fit;
}

memory_block* coalesce_blocks(memory_block* block) {
    // If the next block exists and is free, combine them.
    if (block->next != NULL && block->next->free) {
        memory_block* next_block = block->next;

        // Update the size of the current block with the next blocks size
        block->size += next_block->size + sizeof(memory_block);

        // If next_block has a block in-front of it, update the pointers
        if (next_block->next != NULL) {
            block->next = next_block->next;
            next_block->next->prev = block;
        } else {
            // If next_block doesn't have something in-front of it, then it's the tail and we need to update pointers accordingly
            GLOBAL_HEAP_TAIL = block;
            block->next = NULL;
        }
    }

    // If the prev block exists and is free, combine the prev block with the current block.
    if (block->prev != NULL && block->prev->free) {
        memory_block* prev_block = block->prev;

        // Update the size of the previous block with the current block size
        prev_block->size += block->size + sizeof(memory_block);

        // If the current block has a block in-front of it, update the pointers
        if (block->next != NULL) {
            prev_block->next = block->next;
            block->next->prev = prev_block;
        } else {
            // If the current block doesn't have something in-front of it, then it's the tail and we need to update pointers accordingly
            GLOBAL_HEAP_TAIL = prev_block;
            prev_block->next = NULL;
        }
        return prev_block;
    }
    return block;
}

memory_block* split_block(memory_block* block, size_t requested_size) {
    size_t remaining_size = block->size - requested_size - sizeof(memory_block);

    memory_block* new_block = (memory_block*)((char*)block + sizeof(memory_block) + requested_size);

    // Update the size of the original block and mark it as being used
    block->size = requested_size;
    block->free = false;

    // Initialize the new_block size and free flag
    new_block->size = remaining_size;
    new_block->free = true;

    // Update pointers
    // [ block ] -> [ neighbor]
    // [ block ] -> [ new_block ] -> [ neighbor ]
    new_block->next = block->next;
    new_block->prev = block;

    if (block->next != NULL)
        block->next->prev = new_block;
    else
        GLOBAL_HEAP_TAIL = new_block;

    block->next = new_block;

    return block;
}

void print_out_heap() {
    memory_block *current = GLOBAL_HEAP_HEAD;

    printf("\nCurrent Heap:\n");
    while (current != NULL) {
        printf("Block at %p | payload size = %zu | free = %d\n",
               (void*)current,
               current->size,
               current->free);
        current = current->next;
    }
    printf("\n");
}

void print_current_block(memory_block* current) {
    printf("Block at %p | payload size = %zu | free = %d\n",
               (void*)current,
               current->size,
               current->free);
}

// -------------------------------------
//           TESTING
// -------------------------------------

void main() {
    printf("Memory block struct size: %d\n", sizeof(memory_block));

    int *arr = my_malloc(10 * sizeof(int));

    for (int i = 0; i < 10; i++) {
        arr[i] = i;
    }

    print_out_heap();

    int *arr2 = my_malloc(5 * sizeof(int));

    for (int i = 0; i < 5; i++) {
        arr2[i] = i;
    }

    my_free(arr);
    print_out_heap();

    my_free(arr2);
    print_out_heap();

    int *arr3 = my_malloc(3 * sizeof(int));
    for (int i = 0; i < 3; i++) {
        arr3[i] = i;
    }

    print_out_heap();
}