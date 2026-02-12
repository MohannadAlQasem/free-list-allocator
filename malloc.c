#include <stddef.h>
#include <unistd.h>
#include <stdint.h>

typedef struct header {
    size_t  size;
    unsigned free;     
    struct header *next;
} header_t;

header_t *head = NULL;
header_t *tail = NULL;

header_t *extend(size_t payload_size) {
    size_t total = (payload_size + sizeof(header_t) + 7) & ~7;  // 8-byte align

    header_t *new_block = (header_t *)sbrk(total);
    if (new_block == (void *)-1) {
        return NULL;
    }

    new_block->size = total;
    new_block->free = 1;
    new_block->next = NULL;

    if (tail) {
        tail->next = new_block;
        tail = new_block;
    } else {
        head = tail = new_block;
    }

    return new_block;
}

void *allocate(size_t size) {
    if (size == 0) {
        return NULL;
    }

    size_t needed = size + sizeof(header_t);

    header_t *curr = head;
    header_t *prev = NULL;

    while (curr) {
        if (curr->free && curr->size >= needed) {

            if (curr->size >= needed + sizeof(header_t)) {
                header_t *remainder = (header_t *)((char *)curr + needed);

                remainder->size = curr->size - needed;
                remainder->free = 1;
                remainder->next = curr->next;

                if (prev) {
                    prev->next = remainder;
                } else {
                    head = remainder;
                }
                if (remainder->next == NULL) {
                    tail = remainder;
                }

                curr->size = needed;
            } else {

                if (prev) {
                    prev->next = curr->next;
                } else {
                    head = curr->next;
                }
                if (curr->next == NULL) {
                    tail = prev;
                }
            }

            curr->free = 0;
            return (char *)curr + sizeof(header_t);
        }


        prev = curr;
        curr = curr->next;
    }


    header_t *new_block = extend(size);
    if (new_block == NULL) {
        return NULL;
    }
    new_block->free = 0;
    return (char *)new_block + sizeof(header_t);
}

void Free(void *ptr) {
    if (!ptr) {
        return;
    }

    header_t *block = (header_t *)((char *)ptr - sizeof(header_t));
    if (block->free) {
        return;
    }
    block->free = 1;


    header_t *prev = NULL;
    header_t *curr = head;
    while (curr && (uintptr_t)curr < (uintptr_t)block) {
        prev = curr;
        curr = curr->next;
    }

    block->next = curr;
    if (prev) {
        prev->next = block;
    } else {
        head = block;
    }
    if (!block->next) {
        tail = block;
    }


    if (block->next && block->next->free &&
        (char *)block + block->size == (char *)block->next) {
        block->size += block->next->size;
        block->next = block->next->next;
        if (block->next == NULL) {
            tail = block;
        }
    }


    if (prev && prev->free &&
        (char *)prev + prev->size == (char *)block) {
        prev->size += block->size;
        prev->next = block->next;
        if (prev->next == NULL) {
            tail = prev;
        }
    }
}