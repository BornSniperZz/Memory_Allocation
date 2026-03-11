#include "malloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ------------------------------
// Basic Allocation / Free Tests
// ------------------------------
void test_basic_allocation() {
    printf("=== Basic malloc/free test ===\n");

    int *arr = my_malloc(10 * sizeof(int));
    for (int i = 0; i < 10; i++) arr[i] = i * 2;
    printf("After allocating arr[10]:\n");
    print_out_heap();

    int *arr2 = my_malloc(5 * sizeof(int));
    for (int i = 0; i < 5; i++) arr2[i] = i + 100;
    printf("After allocating arr2[5]:\n");
    print_out_heap();

    my_free(arr);
    printf("After freeing arr[10]:\n");
    print_out_heap();

    int *arr3 = my_malloc(3 * sizeof(int));
    for (int i = 0; i < 3; i++) arr3[i] = i + 200;
    printf("After allocating arr3[3]:\n");
    print_out_heap();

    my_free(arr2);
    my_free(arr3);
    printf("After freeing all arrays:\n");
    print_out_heap();
}

// ------------------------------
// Edge Case Tests
// ------------------------------
void test_edge_cases() {
    printf("\n=== Edge case tests ===\n");

    // Zero-size allocation
    int *zero = my_malloc(0);
    if (!zero) printf("Zero-size malloc returned NULL as expected\n");

    // Freeing NULL
    printf("Freeing NULL pointer...\n");
    my_free(NULL); // should not crash

    // Small allocations to test fragmentation
    int *small[20];
    for (int i = 0; i < 20; i++) {
        small[i] = my_malloc(1 * sizeof(int));
        *small[i] = i;
    }
    print_out_heap();

    // Free every other block to test coalescing
    for (int i = 0; i < 20; i += 2) my_free(small[i]);
    printf("After freeing every other small block:\n");
    print_out_heap();

    // Free remaining blocks
    for (int i = 1; i < 20; i += 2) my_free(small[i]);
    printf("After freeing all small blocks:\n");
    print_out_heap();
}

// ------------------------------
// Block Splitting Test
// ------------------------------
void test_block_splitting() {
    printf("\n=== Block Splitting Test ===\n");

    int *large = my_malloc(200);
    printf("After allocating large block:\n");
    print_out_heap();

    my_free(large);
    printf("After freeing large block:\n");
    print_out_heap();

    int *small = my_malloc(80);
    printf("After allocating smaller block (should split if supported):\n");
    print_out_heap();

    my_free(small);
}

// ------------------------------
// Coalescing Test
// ------------------------------
void test_coalescing() {
    printf("\n=== Coalescing Test ===\n");

    int *a = my_malloc(64);
    int *b = my_malloc(64);
    int *c = my_malloc(64);

    printf("After allocating three blocks:\n");
    print_out_heap();

    my_free(b);
    my_free(a);

    printf("After freeing adjacent blocks (should coalesce):\n");
    print_out_heap();

    my_free(c);
}

// ------------------------------
// Large Allocation Test
// ------------------------------
void test_large_allocation() {
    printf("\n=== Large Allocation Test ===\n");

    void *big = my_malloc(5000);

    if (big)
        printf("Large allocation successful\n");
    else
        printf("Large allocation failed\n");

    print_out_heap();

    my_free(big);
}

// ------------------------------
// Randomized Stress Test
// ------------------------------
void test_random_stress() {
    printf("\n=== Randomized Stress Test ===\n");

    void* ptrs[100] = {0};

    for (int i = 0; i < 1000; i++) {

        int idx = rand() % 100;

        if (ptrs[idx] == NULL) {
            size_t size = (rand() % 128) + 1;
            ptrs[idx] = my_malloc(size);

            if (ptrs[idx])
                memset(ptrs[idx], 0xA5, size);
        }
        else {
            my_free(ptrs[idx]);
            ptrs[idx] = NULL;
        }
    }

    print_out_heap();
}

// ------------------------------
// Main
// ------------------------------
int main() {
    srand((unsigned int)time(NULL));  // Seed for random tests

    // Basic Malloc/Free Tests that ChatGPT generously generated for me :)
    test_basic_allocation();
    test_edge_cases();
    test_block_splitting();
    test_coalescing();
    test_large_allocation();
    test_random_stress();

    printf("All tests have finished!\n");

    return 0;
}
