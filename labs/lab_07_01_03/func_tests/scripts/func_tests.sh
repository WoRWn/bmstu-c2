#!/bin/bash

passed=0
failed=0

cd func_tests/scripts || exit

i=1
for input in ../data/pos_*_in.txt
do
    num=$(printf "%02d" $i)
    expected="../data/pos_${num}_out.txt"
    args_file="../data/pos_${num}_args.txt"
    
    if [[ ! -f "$args_file" ]]; then
        args_file=""
    fi
    
    bash ./pos_case.sh "$input" "$expected" "$args_file"
    exit_code=$?
    
    if [[ $exit_code -eq 0 ]]; then
        ((passed++))
        echo "[+] Позитивный тест $i пройден"
    else
        ((failed++))
        echo "[-] Позитивный тест $i провален"
    fi
    ((i++))
done

i=1
for input in ../data/neg_*_in.txt
do
    num=$(printf "%02d" $i)
    args_file="../data/neg_${num}_args.txt"
    
    if [[ ! -f "$args_file" ]]; then
        args_file=""
    fi
    
    bash ./neg_case.sh "$input" "$args_file"
    exit_code=$?
    
    if [[ $exit_code -eq 0 ]]; then
        ((passed++))
        echo "[+] Негативный тест $i пройден"
    else
        ((failed++))
        echo "[-] Негативный тест $i провален"
    fi
    ((i++))
done

echo "Результаты тестирования:"
echo "Пройдено: $passed"
echo "Провалено: $failed"

exit $(( failed > 0 ? 1 : 0 ))