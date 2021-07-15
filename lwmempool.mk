ifeq (${MDEBUG}, 1)
$(warning "=========================== lwmempool.mk" ===========================")
endif
MEM_UTILS_SRC_PATH=$(CORE_SRC_PATH)/core-utils/lwmempool
MEM_UTILS_DST_PATH=$(CORE_DST_PATH)/core-utils/lwmempool

MEM_UTILS_LIB=$(CORE_DST_PATH)/liblw_mem_pool.a
CORE_LIBS+=$(MEM_UTILS_LIB)

MEM_UTILS_OBJS = \
	$(MEM_UTILS_DST_PATH)/lwmempool.o \
	$(MEM_UTILS_DST_PATH)/lwmempool_cmd.o


# dependecies check
-include $(MEM_UTILS_OBJS:.o=.d)

$(MEM_UTILS_LIB): $(MEM_UTILS_OBJS)
	$(TRACE_AR)
	$(Q)$(AR) rc $@ $^

$(MEM_UTILS_DST_PATH)/%.o : $(MEM_UTILS_SRC_PATH)/%.c
	@mkdir -p $(dir $@)
	$(TRACE_CC)
	@$(GCC) -c $(CORE_CFLAGS) $< -o $@
	@$(GCC) -c $(CORE_CFLAGS) -MM -MT $@ -MF $(subst .o,.d,$@) $< -o $(subst .o,.d,$@)

$(MEM_UTILS_LIB)-clean:
	rm -rf $(MEM_UTILS_LIB)
	rm -rf $(MEM_UTILS_DST_PATH)
