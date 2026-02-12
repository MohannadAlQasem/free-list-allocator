#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

// Header structure for memory blocks
typedef struct header {
    size_t size;          // Payload size (user data, including header in calculations)
    unsigned free;        // Flag: 1 if free, 0 if allocated
    struct header *next;  // Pointer to next free block in the list
} header_t;

// Global free list pointers
extern header_t *head;
extern header_t *tail;

// Function prototypes
header_t *extend(size_t size);  // Extends the heap

void *allocate(size_t size);  // Allocates 'size' bytes

void Free(void *ptr);  // Frees the allocated block

#endif
