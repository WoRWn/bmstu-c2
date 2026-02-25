#!/usr/bin/env bash

verbose=false
if [[ $# -gt 3 ]]; then
    exit 2
elif [[ $# -lt 2 ]]; then
    exit 2
elif [[ $# == 3 ]]; then
    if [[ $3 == "-v" ]]; then
        verbose=true
    else
        exit 2
    fi
fi

if ! [[ -f $1 ]]; then
    if $verbose; then
        echo "Файл 1 не найден"
    fi
    exit 2
elif ! [[ -f $2 ]]; then
    if $verbose; then
        echo "Файл 2 не найден"
    fi
    exit 2
fi

flag1=$(grep "Result:" "$1")
flag2=$(grep "Result:" "$2")

if [[ $flag1 == "" ]]; then
    truncated_text1=""
else
    text1="$(cat "$1")"
    truncated_text1="${text1#*Result:}"
fi

if [[ $flag2 == "" ]]; then
    truncated_text2=""
else
    text2="$(cat "$2")"
    truncated_text2="${text2#*Result:}"
fi

if $verbose; then
    echo "Файл 1: ${truncated_text1[*]}"
    echo "Файл 2: ${truncated_text2[*]}"
fi

if [[ ${truncated_text1} == "${truncated_text2}" ]]; then
    if $verbose; then
        echo "Тексты совпадают"
    fi
    exit 0
else
    if $verbose; then
        echo "Тексты не совпадают"
    fi
    exit 1
fi
