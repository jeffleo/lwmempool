/**
 *@file lwmempool_iproto.h
 *
 *@brief lwmempool internal prototypes
 *
 *@author Jeffrey Leong
 *
 */
#ifndef LW_MEMPOOL_IPROTO_H
#define LW_MEMPOOL_IPROTO_H

#include "lwmempool_idefs.h"

/* Diagnostics Utils used in lwmempool_cmd */

/**
 *@brief print memory pool usage data
 *
 */
void print_mempool_info(void);

#ifdef DEBUG_LWMEMPOOLS
/**
 *@brief Get pool from idx
 *
 *@param idx pool index that can determined from mempool_info
 *@return lwmempool_ref_t
 */
lwmempool_ref_t idxtopoolref(int idx);

/**
 *@brief Dump pool data in rows of 4 byte
 *
 *@param pool
 */
void dumpmempool(lwmempool_ref_t pool);
#endif
#endif