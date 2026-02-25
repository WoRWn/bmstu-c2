CC := gcc
CFLAGS := -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -Ilib/inc

lib_type := static
mode := release

OUT_DIR := lib/out
SRC_DIR := lib/src
INC_DIR := lib/inc

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OUT_DIR)/%.o)

LIB_SRCS := $(filter-out $(SRC_DIR)/main.c, $(SRCS))
LIB_OBJS := $(LIB_SRCS:$(SRC_DIR)/%.c=$(OUT_DIR)/%.o)

ifeq ($(lib_type), static)
    LIB_FILE := lib/libarr.a
    LINK_FLAGS := -Llib -larr
	
else ifeq ($(lib_type), shared)
    LIB_FILE := lib/libarr.so
    LINK_FLAGS := -Llib -larr -Wl,-rpath,lib
    CFLAGS += -fPIC

else ifeq ($(lib_type), loadable)
    LIB_FILE := lib/libarr.so
    LINK_FLAGS := -ldl
    CFLAGS += -DDYNAMIC_LOAD
endif

$(LIB_FILE): $(LIB_OBJS)
	@mkdir -p lib
ifeq ($(lib_type), static)
	ar cr $@ $^
else
	$(CC) -shared $^ -o $@
endif

$(OUT_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR)/%.d: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MM -MT $(@:.d=.o) $< > $@

NODEPS := clean

ifeq (0, $(words $(findstring $(MAKECMDGOALS), $(NODEPS))))
    -include $(OBJS:%.o=%.d)
endif

.PHONY: clean

clean:
	rm -rf $(OUT_DIR) lib/libarr.*