#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdint.h>
#include "lwmempool_idefs.h"
#include "lwmempool_iproto.h"

/* head of lwmempool linked list */
static struct lwmempool_desc lwmempools_list = {0};

/* allocation handler stubs */
_package void *allocstub(size_t s)
{
    return NULL;
}

_package enum mempool_rsp freestub(void *p)
{
    return mempool_uninitialized;
}

_package enum mempool_rsp pushstub(void *p)
{
    return mempool_uninitialized;
}

_package void *popstub(void)
{
    return NULL;
}

_package void *peekstub(void)
{
    return NULL;
}

/**
 *@brief Initialize a lwmempool object
 *
 *@param name       mempool name
 *@param numBlocks  num of objects expected to fill
 *@param objSize    data size in bytes
 *@param poolref    mempool pointer
 *@param memory     [optional] provide static memory space, otherwise mallocs on heap
 *@param alloc      [optional] alloc handler. Only define alloc+free or push+pop
 *@param free       [optional] free handler. Only define alloc+free or push+pop
 *@param push       [optional] push handler. Only define alloc+free or push+pop
 *@param pop        [optional] pop handler. Only define alloc+free or push+pop
 *@param peek       [optional] peek handler
 *@return enum mempool_rsp
 */
_global enum mempool_rsp lwmempool_init(const char *name, uint16_t numBlocks, size_t objSize, lwmempool_ref_t poolref,
                     void *memory, allocfunc alloc, freefunc free, pushfunc push, popfunc pop, peekfunc peek)
{
    struct lwmempool_desc* next_lw_mempool = NULL;
    struct lwmempool_desc* prev_lw_mempool = NULL;

    if (poolref == NULL)
    {
        return mempool_error;
    }
    else if (poolref->head == NULL)
    {
        /* init lwmempool */
        memset((void *)poolref, 0, sizeof(lwmempool_t));
        if (alloc && free)
        {
            poolref->alloc = alloc ? alloc : &allocstub;
            poolref->free = free ? free : &freestub;
        }
        else if (push && pop)
        {
            poolref->push = push ? push : &pushstub;
            poolref->pop = pop ? pop : &popstub;
            poolref->peek = peek ? peek : &peekstub;
        }
        else
        {
            /* must at least set it to something */
            poolref->alloc = &allocstub;
            poolref->free = &freestub;
            poolref->push = &pushstub;
            poolref->pop = &popstub;
            poolref->peek = &peekstub;
        }

        if (numBlocks == 0 && objSize == 0)
        {
            return mempool_error;
        }

        if (memory == NULL)
        {
            poolref->head = malloc(objSize * numBlocks);
            if (poolref->head == NULL)
            {
                goto malloc_error;
            }
        }
        else
        {
            poolref->head = memory;
        }

        poolref->block_len = objSize;
        poolref->max_blocks = numBlocks;

#ifdef DEBUG_LWMEMPOOLS
        memset(poolref->head, 0xAB, objSize * numBlocks);
#endif

        /* get next available pool desc */
        if (lwmempools_list.pool == NULL)
        {
            lwmempools_list.name = name;
            lwmempools_list.pool = poolref;
        }
        else
        {
            prev_lw_mempool = &lwmempools_list;
            next_lw_mempool = lwmempools_list.next;

            while (next_lw_mempool != NULL)
            {
                prev_lw_mempool = next_lw_mempool;
                next_lw_mempool = prev_lw_mempool->next;
            }
            next_lw_mempool = (struct lwmempool_desc *)calloc(1, sizeof(struct lwmempool_desc));
            if (next_lw_mempool == NULL)
            {
                goto malloc_error;
            }
            prev_lw_mempool->next = next_lw_mempool;
            next_lw_mempool->name = name;
            next_lw_mempool->pool = poolref;
        }
    }

    return mempool_success;

malloc_error:
    printf("mempool malloc failure\n");
    return mempool_error;
}

/* malloc / free use case pattern

alloc:
Although you can't change the size of a block, passing the size parameter
makes this resemble the familiar malloc/free pattern and can also be used
for limit checking.

free:
Freeing memory that is not at top will not release more blocks
of memory to use to keep things simple. If freeing need to recover the memory,
then enclose and call the alloc and free within the same critical section where
possible.
*/

/**
 *@brief returns a block of memory from the pool with size check
 *
 *@param pool
 *@param size
 *@return void* NULL if full or size too large for block
 */
_global void *lwmempool_alloc(lwmempool_ref_t pool, size_t size)
{
    void *top = NULL;

    if (pool && pool->head && size <= pool->block_len)
    {
        if (pool->block_count < pool->max_blocks)
        {
            top = pool->head + pool->block_count * pool->block_len;
            pool->block_count++;
        }
        else if (pool->overflow_hits < UINT8_MAX)
        {
            pool->overflow_hits++;
        }
    }

    return top;
}

/**
 *@brief releases block of memory if datap points to the last block
 *
 *@param pool
 *@param datap
 *@return enum mempool_rsp mempool_success if freed block, mempool_error if not in pool
 */
_global enum mempool_rsp lwmempool_free(lwmempool_ref_t pool, void *datap)
{
    enum mempool_rsp ret = mempool_error;
    void *top = NULL;

    if (!datap || !pool || !pool->head)
    {
        ret = mempool_uninitialized;
    }
    else if ((pool->block_count > 0) && (datap >= pool->head) &&
        (datap <= (pool->head + (pool->max_blocks - 1) * pool->block_len)))
    {
        top = pool->head + (pool->block_count - 1) * pool->block_len;
        if (top == datap)
        {
            pool->block_count--;
            ret = mempool_success;
        }
        else
        {
            /* do nothing */
            ret = mempool_lost_free;
        }
    }

    return ret;
}

/* stack push/pop/peek allocation usage pattern implementation */

/**
 *@brief Copies X bytes of datap to a new block where X the predefined object size
 *@param pool
 *@param datap
 *@return enum mempool_rsp mempool_success if success, mempool_full if full
 */
_global enum mempool_rsp lwmempool_push(lwmempool_ref_t pool, void *datap)
{
    enum mempool_rsp ret = mempool_full;
    void *top = NULL;
    (void)top; // prevent compiler warning

    if (!datap || !pool || !pool->head)
    {
        ret = mempool_uninitialized;
    }
    else if (pool->block_count < pool->max_blocks)
    {
        top = (void *)pool->head + pool->block_count * pool->block_len;
        memcpy(top, datap, pool->block_len);
        pool->block_count++;
        ret = mempool_success;
    }
    else if (pool->overflow_hits < UINT8_MAX)
    {
        pool->overflow_hits++;
    }

    return ret;
}

#if 0
/**
 *@brief Copies str to mempool but checks if null terminated string fits
 *
 *@param pool
 *@param str
 *@return enum mempool_rsp mempool_success if success, mempool_full if full, mempool_error if data is oversized
 */
_global enum mempool_rsp lwmempool_push_str(lwmempool_ref_t pool, char *str);
{
    enum mempool_rsp ret = mempool_full;
    char *top = NULL;
    size_t strsize = 0;
    assert(str);
    assert(pool);
    assert(pool->head);

    for (strsize = 0; !str[strsize]; strsize++)
    {
        if (strsize >= pool->block_len)
        {
            return mempool_error;
        }
    }

    top = lwmempool_alloc(pool, strsize);
    if (top != NULL)
    {
        memcpy(top, str, strsize - 1);
        top[strsize] = '\0';
        ret = mempool_success;
    }

    return ret;
}
#endif

/**
 *@brief Releases memory from top of pool and returns the pointer
 *
 *@param pool
 *@return void* NULL if empty, otherwise the top of the pool
 */
_global void *lwmempool_pop(lwmempool_ref_t pool)
{
    void *top = NULL;
    if (pool && pool->head && pool->block_count > 0)
    {
        top = (int8_t *)pool->head + (pool->block_count - 1) * pool->block_len;
        pool->block_count--;
    }

    return top;
}

/**
 *@brief returns pointer to last block added
 *
 *@param pool
 *@return void* NULL if empty or undefined pool, otherwise the top of the pool
 */
void *lwmempool_peek(lwmempool_ref_t pool)
{
    void *top = NULL;

    if (pool && pool->head && pool->block_count > 0)
    {
        top = (int8_t *)pool->head + (pool->block_count - 1) * pool->block_len;
    }

    return top;
}

/**
 *@brief print memory pool usage data
 *
 */
_package void print_mempool_info(void)
{
    struct lwmempool_desc* tmp_lw_mem_pool = &lwmempools_list;
    printf("\nmempool info:\n");
    for (int i = 0; tmp_lw_mem_pool != NULL; i++)
    {
        printf("[%d] %s:\n", i, tmp_lw_mem_pool->name);
        printf("\tUsage: %u / %u\n", tmp_lw_mem_pool->pool->block_count, tmp_lw_mem_pool->pool->max_blocks);
        printf("\tBlock Size: %lu\n", tmp_lw_mem_pool->pool->block_len);
        printf("\tPool size: %u bytes\n", (unsigned int)(tmp_lw_mem_pool->pool->head +
        tmp_lw_mem_pool->pool->max_blocks*tmp_lw_mem_pool->pool->block_len)
          - (int)tmp_lw_mem_pool->pool->head);
        printf("\tOverflow hits: %u\n", tmp_lw_mem_pool->pool->overflow_hits);

        tmp_lw_mem_pool = tmp_lw_mem_pool->next;
    }
}

#ifdef DEBUG_LWMEMPOOLS

/**
 *@brief Get pool from idx
 *
 *@param idx pool index that can determined from mempool_info
 *@return lwmempool_ref_t
 */
_package lwmempool_ref_t idxtopoolref(int idx)
{
    int i = 0;
    struct lwmempool_desc* tmp_lw_mem_pool = &lwmempools_list;

    for (i = 0; i < idx && tmp_lw_mem_pool != NULL; i++)
    {
        tmp_lw_mem_pool = tmp_lw_mem_pool->next;
    }

    return (i == idx && tmp_lw_mem_pool) ? tmp_lw_mem_pool->pool : NULL;
}

/**
 *@brief Dump pool data in rows of 4 byte
 *
 *@param pool
 */
_package void dumpmempool(lwmempool_ref_t pool)
{
    if (pool && pool->head)
    {
        int8_t *p = (int8_t *)pool->head;
        for (int i = 0; i < pool->max_blocks * pool->block_len; i += 4)
        {
            printf("%02X %02X %02X %02X\n", (unsigned int)p[i] & 0xFF, (unsigned int)p[i + 1] & 0xFF,
            (unsigned int)p[i + 2] & 0xFF, (unsigned int)p[i + 3] & 0xFF);
        }
    }
}

#endif
