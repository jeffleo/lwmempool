#include <stdio.h>
#include <string.h>
#include "lwmempool_idefs.h"
#include "lwmempool_iproto.h"
#include "FreeRTOS.h"
#include "FreeRTOSConfig.h"
#include "CLI/FreeRTOS_CLI.h"

#ifdef DEBUG_LWMEMPOOLS
#include "include/lwmempool_udefs.h"
LWMEMPOOL_DEFINE_STATIC(testpool, 3, 5)
#endif

/**
 *@brief lwmempool CLI cmd handler
 *
 *@return BaseType_t
 */
_local BaseType_t lwmempool_cmd ( CLI_FUNCTION_PARAMS_LINE )
{
#ifdef DEBUG_LWMEMPOOLS
	static unsigned char randcount = 1;
	lwmempool_ref_t mempool;
	LWMEMPOOL_INIT(testpool);
#endif
	if (argc == 2 && strcmp(argv[1], "info") == 0)
	{
		print_mempool_info();
		CLI_PF("\n");
		return pdFALSE;
	}

#ifdef DEBUG_LWMEMPOOLS
	else if (argc >= 3) {
		mempool = idxtopoolref(strtol(argv[2], NULL, 10));
		if (mempool == NULL)
		{
			CLI_PF("idx invalid\n");
			return pdFALSE;
		}

		if( strcmp(argv[1], "dump") == 0)
		{
			dumpmempool(mempool);
			return pdFALSE;
		}
		else if (strcmp(argv[1], "push") == 0)
		{
			uint8_t *data = (uint8_t *)calloc(mempool->block_len, sizeof(uint8_t));
			if (data != NULL)
			{
				*data = randcount++;
				CLI_PF("push: %d\n", lwmempool_push(mempool, data));
				free(data);
			}
			return pdFALSE;
		}
		else if (strcmp(argv[1], "pop") == 0)
		{
			CLI_PF("pop: %p\n", lwmempool_pop(mempool));
			return pdFALSE;
		}
		else if (strcmp(argv[1], "alloc") == 0)
		{
			CLI_PF("alloc: %p\n", lwmempool_alloc(mempool, mempool->block_len));
			return pdFALSE;
		}
		else if (strcmp(argv[1], "free") == 0 && argc == 4)
		{
			if (((((char *)argv[3])[0]) >= '0') && ((((char *)argv[3])[0]) <= '9'))
			{
				unsigned long data = (unsigned long)strtoll(((const char *)(argv[3])), NULL, 16);
				void *p = (void *)data;
				CLI_PF("free: %p\t", (void *)p);
				CLI_PF("result: %d\n", lwmempool_free(mempool, p));
			}
			return pdFALSE;
		}
	}
#endif

	CLI_PF("lwmempool tool\n"
		"Options:\n"
		"\tinfo             - print info of mempools 0 to N\n"
#ifdef DEBUG_LWMEMPOOLS
		"\tdump  [N]        - Dump mempool N\n"
		"\tpush  [N]        - push random data to mempool N\n"
		"\tpop   [N]        - pop from mempool N\n"
		"\talloc [N]        - alloc memory block from mempool N\n"
		"\tfree  [N] [p]    - free memory block pointed by p from mempool N\n"
#endif
		"");
	return pdFALSE;

}

_local const CLI_Command_Definition_t xlwmempool_cmd =
{
	(const int8_t *)"lwmempool",
	(const int8_t *)"lightweight mempool tool",
	0,
	-1,
	(const pdCOMMAND_LINE_CALLBACK_EXT)lwmempool_cmd
};

/**
 *@brief Register lwmempool FreeRTOS CLI command
 *
 *@return long FreeRTOS_CLIRegisterCommand error pass through
 */
_global long lwmempool_CLI_cmd_register(void)
{
  return FreeRTOS_CLIRegisterCommand(&xlwmempool_cmd);
}