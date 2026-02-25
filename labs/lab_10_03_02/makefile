CC := gcc
CFLAGS := -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -Iinc

OUT_DIR := ./
SRC_DIR := ./
UNIT_DIR := ./

SRCS := $(wildcard $(SRC_DIR)/associative_array_impl2.c)
UNIT_SRCS := $(wildcard $(UNIT_DIR)/check_*.c)

OBJS := $(SRCS:%.c=%.o)
UNIT_OBJS := $(UNIT_SRCS:%.c=%.o)

NO_MAIN_OBJS := $(filter-out ./main.o, $(OBJS))

ifeq ($(mode), debug)
	CFLAGS += -g3
endif

ifeq ($(mode), release)
	CFLAGS += -DNDEBUG -g0
endif

unit_tests.exe: $(NO_MAIN_OBJS) $(UNIT_OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lcheck -lpthread -lm -lrt

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.d: %.c
	$(CC) $(CFLAGS) -MM -MT $(@:.d=.o) $< > $@

NODEPS := clean unit

ifeq (0, $(words $(findstring $(MAKECMDGOALS), $(NODEPS))))
	-include $(OBJS:%.o=%.d)
	-include $(UNIT_OBJS:%.o=%.d)
endif

.PHONY: clean unit

clean:
	rm -rf *.o *.d *.exe

unit: unit_tests.exe
	./unit_tests.exe

unit_asan:
	$(MAKE) unit_tests.exe mode=asan
	./unit_tests.exe

unit_ubsan:
	$(MAKE) unit_tests.exe mode=ubsan
	./unit_tests.exe

unit_msan:
	$(MAKE) unit_tests.exe mode=msan
	./unit_tests.exe

unit_valgrind: unit_tests.exe
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./unit_tests.exe
