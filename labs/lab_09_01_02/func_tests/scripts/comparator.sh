#!/bin/bash

if [ "$#" -lt 2 ]; then
    exit 4
fi

file1_path=$1
file2_path=$2

if ! [[ -f "$file1_path" && -f "$file2_path" ]]; then
    exit 5
fi

if ! [[ -r "$file1_path" && -r "$file2_path" ]]; then
    exit 6
fi

if cmp -s "$file1_path" "$file2_path"; then
    exit 0
else
    exit 1
fi