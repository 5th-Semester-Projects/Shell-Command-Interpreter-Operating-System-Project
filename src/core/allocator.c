/*
 * ============================================================================
 * Custom Memory Allocator for CASH-X Shell
 * ============================================================================
 * This module implements a simple memory allocator using a free-list approach
 * for efficient memory management of parsing buffers and temporary structures.
 * 
 * The allocator maintains a pool of memory and tracks allocated/free blocks
 * using a linked list structure with thread-safety via mutex locks.
 * ============================================================================
 */

#include "cashx.h"

/* Initialize the custom memory allocator with a pre-allocated pool */
int allocator_initialize(MemoryAllocator *alloc, size_t pool_size) {
    if (!alloc || pool_size == 0) {
        return -1;
    }
    
    /* Allocate the memory pool from system heap */
    alloc->pool = malloc(pool_size);
    if (!alloc->pool) {
        error_print("Failed to allocate memory pool of size %zu", pool_size);
        return -1;
    }
    
    alloc->pool_size = pool_size;
    
    /* Initialize the free list with one large block */
    alloc->free_list = (MemoryBlock *)alloc->pool;
    alloc->free_list->size = pool_size - sizeof(MemoryBlock);
    alloc->free_list->is_free = 1;
    alloc->free_list->next = NULL;
    
    /* Initialize thread safety mutex */
    pthread_mutex_init(&alloc->lock, NULL);
    
    return 0;
}

/* Allocate memory from the custom allocator pool */
void *allocator_malloc(MemoryAllocator *alloc, size_t size) {
    if (!alloc || size == 0) {
        return NULL;
    }
    
    pthread_mutex_lock(&alloc->lock);
    
    /* Find first-fit free block */
    MemoryBlock *current = alloc->free_list;
    MemoryBlock *prev = NULL;
    
    while (current != NULL) {
        if (current->is_free && current->size >= size) {
            /* Found suitable block */
            
            /* Split block if remaining space is sufficient */
            if (current->size >= size + sizeof(MemoryBlock) + ALLOCATOR_BLOCK_SIZE) {
                MemoryBlock *new_block = (MemoryBlock *)((char *)current + 
                                         sizeof(MemoryBlock) + size);
                new_block->size = current->size - size - sizeof(MemoryBlock);
                new_block->is_free = 1;
                new_block->next = current->next;
                
                current->size = size;
                current->next = new_block;
            }
            
            current->is_free = 0;
            pthread_mutex_unlock(&alloc->lock);
            
            /* Return pointer to usable memory (after block header) */
            return (void *)((char *)current + sizeof(MemoryBlock));
        }
        
        prev = current;
        current = current->next;
    }
    
    pthread_mutex_unlock(&alloc->lock);
    
    /* No suitable block found */
    return NULL;
}

/* Free previously allocated memory back to the pool */
void allocator_free(MemoryAllocator *alloc, void *ptr) {
    if (!alloc || !ptr) {
        return;
    }
    
    pthread_mutex_lock(&alloc->lock);
    
    /* Get block header from user pointer */
    MemoryBlock *block = (MemoryBlock *)((char *)ptr - sizeof(MemoryBlock));
    block->is_free = 1;
    
    /* Coalesce adjacent free blocks to reduce fragmentation */
    MemoryBlock *current = alloc->free_list;
    
    while (current != NULL && current->next != NULL) {
        if (current->is_free && current->next->is_free) {
            /* Merge current with next block */
            current->size += sizeof(MemoryBlock) + current->next->size;
            current->next = current->next->next;
        } else {
            current = current->next;
        }
    }
    
    pthread_mutex_unlock(&alloc->lock);
}

/* Destroy the allocator and release all resources */
void allocator_destroy(MemoryAllocator *alloc) {
    if (!alloc) {
        return;
    }
    
    pthread_mutex_lock(&alloc->lock);
    
    if (alloc->pool) {
        free(alloc->pool);
        alloc->pool = NULL;
    }
    
    alloc->free_list = NULL;
    alloc->pool_size = 0;
    
    pthread_mutex_unlock(&alloc->lock);
    pthread_mutex_destroy(&alloc->lock);
}
