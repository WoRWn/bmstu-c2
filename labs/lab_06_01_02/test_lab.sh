#!/usr/bin/env bash

flag=true

./build_debug_asan.sh
rc1=$?
cd func_tests/scripts || exit
./func_tests.sh
rc2=$?
cd ../..
if [[ $rc1 -ne 0 || $rc2 -ne 0 ]]; then
    echo "[-] Адресный санитайзер обнаружил ошибку."
    flag=false
else
    echo "[+] Адресный санитайзер ошибок не обнаружил."
fi

./build_debug_msan.sh
rc1=$?
cd func_tests/scripts || exit
./func_tests.sh
rc2=$?
cd ../..
if [[ $rc1 -ne 0 || $rc2 -ne 0 ]]; then
    echo "[-] Санитайзер памяти обнаружил ошибку."
    flag=false
else
    echo "[+] Санитайзер памяти ошибок не обнаружил."
fi

./build_debug_ubsan.sh
rc1=$?
cd func_tests/scripts || exit
./func_tests.sh
rc2=$?
cd ../..
if [[ $rc1 -ne 0 || $rc2 -ne 0 ]]; then
    echo "[-] Санитайзер неопределенного поведения обнаружил ошибку."
    flag=false
else
    echo "[+] Санитайзер неопределенного поведения ошибок не обнаружил."
fi

./check_scripts.sh
rc=$?
if [[ $rc -ne 0 ]]; then
    echo "[-] В скриптах были обнаружены ошибки."
    flag=false
else
    echo "[+] В скриптах ошибок обнаружено не было."
fi

echo $'\nАнализ покрытия кода:'
./build_debug.sh
./collect_coverage.sh
rc=$?
if [[ $rc -ne 0 ]]; then
    flag=false
fi
./clean.sh

if $flag; then
    exit 0
else 
    exit 1
fi
