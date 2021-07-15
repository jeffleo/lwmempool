/**
 *@file lwmempool_uproto.h
 *
 *@brief lwmempool external function prototypes
 *
 *@author Jeffrey Leong
 *
 */
#ifndef LW_MEMPOOL_UPROTO_H
#define LW_MEMPOOL_UPROTO_H

#include "../lwmempool_idefs.h"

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
enum mempool_rsp lwmempool_init(const char *name, size_t numBlocks, size_t objSize, lwmempool_ref_t poolref,
                     void *memory, allocfunc alloc, freefunc free, pushfunc push, popfunc pop, peekfunc peek);

/**
 *@brief returns a block of memory from the pool with size check
 *
 *@param pool
 *@param size
 *@return void* NULL if full or size too large for block
 */
void *lwmempool_alloc(lwmempool_ref_t pool, size_t size);

/**
 *@brief releases block of memory if datap points to the last block
 *
 *@param pool
 *@param datap
 *@return enum mempool_rsp mempool_success if freed block, mempool_error if not in pool
 */
enum mempool_rsp lwmempool_free(lwmempool_ref_t pool, void *datap);

/**
 *@brief Copies X bytes of datap to a new block where X is the predefined object size
 *@param pool
 *@param datap
 *@return enum mempool_rsp mempool_success if success, mempool_full if full
 */
enum mempool_rsp lwmempool_push(lwmempool_ref_t pool, void *datap);

#if 0 /* unused*/
/**
 *@brief Copies str to mempool but checks if null terminated string fits
 *
 *@param pool
 *@param str
 *@return enum mempool_rsp mempool_success if success, mempool_full if full, mempool_error if data is oversized
 */
enum mempool_rsp lwmempool_push_str(lwmempool_ref_t pool, char *str);
#endif

/**
 *@brief Releases memory from top of pool and returns the pointer
 *
 *@param pool
 *@return void* NULL if empty or undefined pool, otherwise the top of the pool
 */
void *lwmempool_pop(lwmempool_ref_t pool);

/**
 *@brief returns pointer to last block added
 *
 *@param pool
 *@return void* NULL if empty or undefined pool, otherwise the top of the pool
 */
void *lwmempool_peek(lwmempool_ref_t pool);

/**
 *@brief Register lwmempool FreeRTOS CLI command
 *
 *@return long
 */
long lwmempool_CLI_cmd_register(void);

#endif