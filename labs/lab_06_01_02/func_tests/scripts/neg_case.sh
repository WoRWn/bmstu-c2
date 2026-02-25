#!/usr/bin/env bash

ARG=$(cat $1)


"./app.exe" "import" "$3" "$4"
"./app.exe" $ARG

rc=$?

if [[ $rc -ne 0 ]]; then
    exit 0
else
    exit 1
fi
