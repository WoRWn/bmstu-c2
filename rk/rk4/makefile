CC := gcc
CFLAGS := -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -Iinc

OUT_DIR := out
SRC_DIR = src
UNIT_DIR := unit_tests

SRCS := $(wildcard $(SRC_DIR)/*.c)
UNIT_SRCS := $(wildcard $(UNIT_DIR)/*.c)
OBJS := $(SRCS:src/%.c=$(OUT_DIR)/%.o)
UNIT_OBJS := $(UNIT_SRCS:$(UNIT_DIR)/%.c=$(OUT_DIR)/%.o)
NO_MAIN_OBJS := $(filter-out $(OUT_DIR)/main.o, $(OBJS))

enigma.exe: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lm $(LDFLAGS)

unit_tests.exe: $(NO_MAIN_OBJS) $(UNIT_OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lcheck -lpthread -lm -lrt $(LDFLAGS)

$(OUT_DIR)/%.o: src/%.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR)/%.o: unit_tests/%.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR)/%.d: src/%.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) -MM -MT $(@:.d=.o) $< > $@

NODEPS := clean

ifeq (0, $(words $(findstring $(MAKECMDGOALS), $(NODEPS))))
	-include $(OBJS:%.o=%.d)
endif

.PHONY: clean

clean:
	rm -rf $(OUT_DIR) *.exe

