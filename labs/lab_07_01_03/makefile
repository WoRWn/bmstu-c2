CC := gcc
CFLAGS := -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -Iinc
SRCS := $(wildcard src/*.c)
OBJ := out/file_op.o out/arr.o
CHECK_OBJ := unit_tests/check_arr.o unit_tests/check_file_op.o unit_tests/check_main.o

ifeq ($(mode), debug)
	CFLAGS += -g3
endif

ifeq ($(mode), release)
	CFLAGS += -DNDEBUG -g0
endif

app.exe: out/main.o $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

unit_tests.exe: $(CHECK_OBJ) $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@ -lrt -lcheck -lpthread -lm

out/%.o: src/%.c
	@mkdir -p out
	$(CC) $(CFLAGS) -c $< -o $@

out/%.d: src/%.c
	@mkdir -p out
	$(CC) $(CFLAGS) -MM $< > $@

unit_tests/%.o: unit_tests/%.c
	$(CC) $(CFLAGS) -c $< -o $@

NODEPS := clean func func-valgrind unit

ifeq (0, $(words $(findstring $(MAKECMDGOALS), $(NODEPS))))
	include $(SRCS:src/%.c=out/%.d)
endif

.PHONY: clean func func_valgrind unit unit_valgrind

clean:
	rm -rf out *.exe unit_tests/*.o

func: app.exe
	./func_tests/scripts/func_tests.sh

func_valgrind: app.exe
	valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 ./func_tests/scripts/func_tests.sh

unit: unit_tests.exe
	./unit_tests.exe

unit_valgrind: unit_tests.exe
	valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 ./unit_tests.exe