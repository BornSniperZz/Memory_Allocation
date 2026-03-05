#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <stdbool.h>
#include <windows.h>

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
void print_out_heap();
void print_current_block(memory_block* current);

// Global pointer to the head of the heap
memory_block* global_heap_head = NULL;
memory_block* global_heap_tail = NULL;
int alignment_size = 8;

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
    size_t rounded_size = (size + (alignment_size - 1)) & ~(alignment_size - 1);
    printf("Rounded size: %zu\n", rounded_size);

    // Check if the heap is empty, if so, allocate memory to it.
    if (global_heap_head == NULL) {
        // Ask the OS for a new block of system memory
        memory_block* new_block = extend_heap_memory(rounded_size);

        // Check if the new block is valid
        if (new_block == NULL) {
            return NULL;
        }

        // Update the heap head and return the block
        global_heap_head = new_block;
        global_heap_tail = global_heap_head;
        return new_block;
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
    // Mark the best fitted memory block as "used"
    best_fit->free = false;

    printf("Heap after allocation: \n");
    print_out_heap();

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
    memory_block *block = (memory_block*)((memory_block*)block_ptr - 1);

    // Check if the block is already free, preventing double freeing
    if (block->free) {
        return;
    }

    // Mark the block as free
    block->free = true;

    // Need to eventually implement a coalescing function to collapse free blocks
        // This prevents memory fragmentation!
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
    if (global_heap_tail != NULL) {
        global_heap_tail->next = new_block;
        new_block->prev = global_heap_tail;
    } else {
        global_heap_head = new_block;
    }

    global_heap_tail = new_block;
}

memory_block* find_best_fit_memory_block(size_t size) {
    memory_block *current = global_heap_head;
    memory_block *best_fit = NULL;
    while (current != NULL) {
        print_current_block(current);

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

void print_out_heap() {
    memory_block *current = global_heap_head;

    while (current != NULL) {
        printf("Block at %p | size = %zu | free = %d\n",
               (void*)current,
               current->size,
               current->free);

        current = current->next;
    }
}

void print_current_block(memory_block* current) {
    printf("Block at %p | size = %zu | free = %d\n",
               (void*)current,
               current->size,
               current->free);
}

// Later implementations...
    // split_block()
    // coalesce_blocks()

void main() {
    printf("Memory block struct size: %d\n", sizeof(memory_block));

    int *arr = my_malloc(10 * sizeof(int));

    for (int i = 0; i < 10; i++) {
        arr[i] = i;
    }

    print_out_heap();

}