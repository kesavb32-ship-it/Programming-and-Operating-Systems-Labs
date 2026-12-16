// Exercise 2: Memory Segment Address Mapping
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int global_init = 100;   // Data segment (initialized global)
int global_uninit;       // BSS segment (uninitialized global)

int main() {
    int local_var = 30;                          // Stack
    int *heap_var = (int *)malloc(sizeof(int));  // Heap
    *heap_var = 500;

    printf("=== Memory Segment Addresses ===\n\n");
    printf("global_init   (Data):  %p\n", (void *)&global_init);
    printf("global_uninit (BSS):   %p\n", (void *)&global_uninit);
    printf("heap data     (Heap):  %p\n", (void *)heap_var);
    printf("local_var     (Stack): %p\n", (void *)&local_var);

    uintptr_t stack_addr = (uintptr_t)&local_var;
    uintptr_t heap_addr  = (uintptr_t)heap_var;
    uintptr_t diff = stack_addr - heap_addr;

    printf("\nStack - Heap difference: %lu bytes (0x%lx)\n",
           (unsigned long)diff, (unsigned long)diff);

    free(heap_var);
    return 0;
}
