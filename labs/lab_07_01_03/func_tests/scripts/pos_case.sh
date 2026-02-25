#!/bin/bash

stream_in=$(realpath "$1")
stream_out_expect=$(realpath "$2")
args_file=$(realpath "$3" 2>/dev/null)
test_num=$(echo "$1" | grep -o -E '[0-9][0-9]')

cd ../.. || exit 1
temp_dir="./out/"

exit_code=0
comparator_file_result=0
comparator_stream_result=0

if [[ -n "$args_file" && -f "$args_file" ]]; then
    args=$(cat "$args_file")
    ./app.exe $args < "$stream_in" > "$temp_dir/output_$test_num.txt"
    exit_code=$?
    
    if [[ -f "${stream_out_expect%.*}_file.txt" ]]; then
        txt_file=$(echo "$args" | grep -o '[^ ]*\.txt' | tail -1)
        if [[ -n "$txt_file" && -f "$txt_file" ]]; then
            bash "./func_tests/scripts/comparator.sh" "${stream_out_expect%.*}_file.txt" "$txt_file"
            comparator_file_result=$?
        fi
    fi
    
    bash "./func_tests/scripts/comparator.sh" "$stream_out_expect" "$temp_dir/output_$test_num.txt"
    comparator_stream_result=$?
else
    ./app.exe < "$stream_in" > "$temp_dir/output_$test_num.txt"
    exit_code=$?
    bash "./func_tests/scripts/comparator.sh" "$stream_out_expect" "$temp_dir/output_$test_num.txt"
    comparator_stream_result=$?
fi

cd "./func_tests/scripts" || exit 1

if [[ $exit_code -eq 0 ]] && [[ $comparator_file_result -eq 0 ]] && [[ $comparator_stream_result -eq 0 ]]; then
    exit 0
else
    exit 1
fi