#!/usr/bin/env bash

SCRIPTS_DIR="./func_tests/scripts"
ARG=$1

echo $ARG

xargs ./app.exe < $ARG > output.txt

rc=$?

bash "$SCRIPTS_DIR/comparator.sh" "$2" "output.txt"
comparation=$?

if [[ $rc -eq 0 && $comparation -eq 0 ]]; then
    exit 0
else
    exit 1
fi