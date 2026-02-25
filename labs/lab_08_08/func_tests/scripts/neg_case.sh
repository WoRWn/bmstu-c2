#!/bin/bash

stream_in=$(realpath "$1")
args_file=$(realpath "$2" 2>/dev/null)
cd ../.. || exit 1

if [[ -f "$args_file" ]]; then
    args=$(cat "$args_file")
    valgrind ./app.exe $args <"$stream_in" >/dev/null
else
    valgrind ./app.exe <"$stream_in" >/dev/null
fi
exit_code=$?
cd "./func_tests/scripts" || exit 1

if [[ $exit_code -ne 0 ]]; then
    exit 0
else
    exit 1
fi
