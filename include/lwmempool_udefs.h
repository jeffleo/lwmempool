/**
 *@file lwmempool_udef.h
 *
 *@brief lwmempool external definitions for barebones memory pool with a linear allocation scheme
 *
 *@info: Memory pool library implementing just the essentials; to put pre-defined size dynamic
 * allocations to a statically sized contiguous memory space.
 *
 * - Allocation returns NULL when memory full, otherwise it's guaranteed to allocate
 * - When freeing, memory not freed if not at top of memory pool (like a stack)
 * - Can allocate memory for the memory pool dynamically (on the heap) or statically by
 * passing it a predefined memory space
 * - By design, alloc/free is not thread safe, synchronization to be implemented at
 * higher layer by the user as necessary
 * - By design, allocation for each memory blocks won't be automatically aligned,
 * each block are sized as specified and compactly allocated. Only the static allocation for
 * the memory pool will be aligned. If the pool is dynamically allocated, malloc handles alignment.
 *
 * Example Use cases:
 * - Replacing dynamic allocations of large quantity (>100) and small size that only needs
 * LIFO access or only allocates to reduce fragmentation and wasted space for allocation metadata
 * - Pool dynamically allocated objects together to conveniently mark them as
 * not-retained memory should it apply in your use case
 *
 * Background:
 * - Using fixed-size block allocation scheme in a memory pool reduces fragmentation and also overall
 * memory usage by not requireing metadata or alignment per allocation as typically found in malloc
 * and similar allocation schemes. Note there may be a slight performance hit with non-aligned memory
 * which may/may not be significant depending on your access frequency.
 *
 * For details on usage, see macros section below
 *
 *@author Jeffrey Leong
 *
 */

#ifndef LW_MEMPOOL_UDEFS_H
#define LW_MEMPOOL_UDEFS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <ctype.h>
#include "lwmempool_uproto.h"


/* Macros for generic usage of a memory pool with static allocated memory.

There are 2 interfaces implemented to allocate to the memory pool:
a) Use with alloc/free pattern to maintain a pointer to memory. Memory won't be
freed if it isn't at the top of pool for sake of keeping allocation scheme simple.
b) Use with push/pop pattern for LIFO access like a stack
(must define push/pop/peek handlers)

Usage:
1. Include this header and define the following configurations for a lwmempool:
name
    - no spaces allowed, not string, e.g. #define TEST_OBJS_POOL
memory block size
    - the max memory per allocation you'll need, e.g. #define _LWMEMPOOL_BLOCKSIZE_TEST_OBJS sizeof(struct test_obj)
number of memory blocks
    - e.g. #define _LWMEMPOOL_NUMBLOCKS_TEST_OBJS 100

2. Define static mempool data structures with macro:
alloc/free
    LWMEMPOOL_DEFINE_STATIC(name, blockSize, numBlocks)
OR with push/pop/peek
    LWMEMPOOL_STACK_DEFINE_STATIC(name, blockSize, numBlocks)

3. Initalize the memory pool with macro:
alloc/free interface
    LWMEMPOOL_INIT(name)
OR with push/pop/peek interface
    LWMEMPOOL_STACK_INIT(name)

4. Examples accessing the memory pool:
alloc/free interface
    LWMEMPOOL_OBJ(name).alloc(sizeof(obj)) or lwmempool_alloc(LWMEMPOOL_OBJ(name), sizeof(obj))
    LWMEMPOOL_OBJ(name).free(data) or lwmempool_free(LWMEMPOOL_OBJ(name), data)
OR with push/pop/peek interface
    LWMEMPOOL_OBJ(name).push(data) or lwmempool_push(LWMEMPOOL_OBJ(name), sizeof(obj))
    LWMEMPOOL_OBJ(name).pop() or lwmempool_pop(LWMEMPOOL_OBJ(name))
    LWMEMPOOL_OBJ(name).peek() or lwmempool_peek(LWMEMPOOL_OBJ(name))

5. Check your pool usage and overflow with the CLI cmd 'lwmempool info'

*/

#define LWMEMPOOL_OBJ(name) lw_mempool_##name

/* Macros for .alloc/.free programming pattern */
#define LWMEMPOOL_DEFINE_STATIC(name, blockSize, numBlocks)                                                                        \
    static size_t lw_mempool_data_##name[BYTESIZE_TO_ARCHMEMSIZE(blockSize * numBlocks)] __attribute__((aligned(sizeof(size_t)))); \
    lwmempool_t lw_mempool_##name = {.block_len = blockSize, .block_count = numBlocks};                                            \
    static void *mempool_alloc##name(size_t s) { return lwmempool_alloc(&lw_mempool_##name, s); }                                  \
    static enum mempool_rsp mempool_free##name(void *p) { return lwmempool_free(&lw_mempool_##name, p); }

#define LWMEMPOOL_INIT(name)                                                              \
    {                                                                                    \
        lwmempool_init(#name, lw_mempool_##name.block_count, lw_mempool_##name.block_len, \
                       &lw_mempool_##name, lw_mempool_data_##name, mempool_alloc##name,   \
                       mempool_free##name, NULL, NULL, NULL);                             \
        assert(lw_mempool_##name.head);                                                   \
    }

/* Macros for .push/.pop/.peek programming pattern */
#define LWMEMPOOL_STACK_DEFINE_STATIC(name, blockSize, numBlocks)                                                                  \
    static size_t lw_mempool_data_##name[BYTESIZE_TO_ARCHMEMSIZE(blockSize * numBlocks)] __attribute__((aligned(sizeof(size_t)))); \
    lwmempool_t lw_mempool_##name = {.block_len = blockSize, .block_count = numBlocks};                                            \
    static enum mempool_rsp mempool_push##name(void *p) { return lwmempool_push(&lw_mempool_##name, p); }                                       \
    static void *mempool_pop##name(void) { return lwmempool_pop(&lw_mempool_##name); }                                             \
    static void *mempool_peek##name(void) { return lwmempool_peek(&lw_mempool_##name); }

#define LWMEMPOOL_STACK_INIT(name)                                                        \
    {                                                                                    \
        lwmempool_init(#name, lw_mempool_##name.block_count, lw_mempool_##name.block_len, \
                       &lw_mempool_##name, lw_mempool_data_##name, NULL, NULL,            \
                       mempool_push##name, mempool_pop##name, mempool_peek##name);        \
        assert(lw_mempool_##name.head);                                                   \
    }

#endif