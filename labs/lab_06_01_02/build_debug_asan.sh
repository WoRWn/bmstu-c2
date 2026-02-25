#!/usr/bin/env bash

clang ./*.c -g3 -std=c99 -fsanitize=address -fno-omit-frame-pointer -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -o app.exe
