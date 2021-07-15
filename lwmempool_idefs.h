/**
 *@file lwmempool_idefs.h
 *
 *@brief lwmempool internal definitions

 *
 *@author Jeffrey Leong
 *
 */
#ifndef LW_MEMPOOL_IDEF_H
#define LW_MEMPOOL_IDEF_H

#include <stdint.h>
#include <ctype.h>
#include "FreeRTOSConfig.h"
#include "CLI/FreeRTOS_CLI.h"

#define _local static  /* function/variable accessed within local file only */
#define _package       /* accessable within package only, used for fns only */
#define _global        /* function accessed globally, used for functions only */

// #define DEBUG_LWMEMPOOLS
#define ROUNDUP_BY_ARCHMEMSIZE(size) (((size) + sizeof(size_t) - 1) & (~(sizeof(size_t) - 1)))
#define BYTESIZE_TO_ARCHMEMSIZE(size) (ROUNDUP_BY_ARCHMEMSIZE(size) / sizeof(size_t))

enum mempool_rsp
{
    mempool_success,
    mempool_full,
    mempool_error = 0b10,
    mempool_lost_free = 0b100,
    mempool_uninitialized = 0b1000
};

typedef void *(*allocfunc)(size_t size);
typedef enum mempool_rsp (*freefunc)(void *datap);
typedef enum mempool_rsp (*pushfunc)(void *datap);
typedef void *(*popfunc)(void);
typedef void *(*peekfunc)(void);


typedef struct lwmempool
{
    void *head;
    size_t block_len;
    uint16_t block_count;
    uint16_t max_blocks;
    uint8_t overflow_hits;
    union
    {
        allocfunc alloc;
        pushfunc push;
    };
    union
    {
        freefunc free;
        popfunc pop;
    };
    peekfunc peek;
} lwmempool_t;

typedef lwmempool_t *lwmempool_ref_t;

struct lwmempool_desc
{
    const char *name;
    lwmempool_ref_t pool;
    struct lwmempool_desc *next;
};

#endif