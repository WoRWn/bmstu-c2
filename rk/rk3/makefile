CC := gcc
CFLAGS := -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -Iinc

OUT_DIR := out
SRC_DIR = src

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:src/%.c=$(OUT_DIR)/%.o)

app.exe: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lm

$(OUT_DIR)/%.o: src/%.c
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
