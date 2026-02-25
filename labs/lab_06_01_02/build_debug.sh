#!/usr/bin/env bash

gcc -c ./*.c -g3 -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -fprofile-arcs -ftest-coverage
gcc ./*.o -o app.exe -lm -fprofile-arcs -ftest-coverage
