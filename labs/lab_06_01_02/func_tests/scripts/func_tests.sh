#!/usr/bin/env bash

WORK_DIR=$(pwd)
TESTS_DIR="$WORK_DIR/func_tests/data"
SCRIPTS_DIR="$WORK_DIR/func_tests/scripts"

passed_tests=0
failed_tests=0

run_pos_tests() {
    echo "Запуск позитивных тестов..."
    for test_args in "$TESTS_DIR"/pos_*_args.txt; do
        test_name=$(basename "$test_args" "_in.txt")
        test_output="${test_args/_args.txt/_out.txt}"
        test_input_file="${test_args/_args.txt/_in_file.txt}"
        test_input_bin_file="${test_args/_args.txt/_in.bin}"
        test_output_file="${test_args/_args.txt/_out_file.txt}"
        test_output_bin_file="${test_args/_args.txt/_out.bin}"
        test_input="${test_args/_args.txt/_in.txt}"

        echo Test: "$test_name"

        echo "$test_args"

        chmod +x "$SCRIPTS_DIR/pos_case.sh"
        "$SCRIPTS_DIR/pos_case.sh" "$test_args" "$test_output" "$test_input_file" "$test_input_bin_file" "$test_output_file" "$test_output_bin_file" "$test_input"
        result=$?

        if [[ $result -eq 0 ]]; then
            echo "Пройдено"
            passed_tests=$((passed_tests + 1))
        else
            echo "Провалено"
            failed_tests=$((failed_tests + 1))
        fi
    done
}

run_neg_tests() {
    echo "Запуск негативных тестов..."

    neg_tests=$(ls "$TESTS_DIR"/neg_*_in.txt 2>/dev/null)
    if [[ -z $neg_tests ]]; then
        echo "Не нашлось негативных тестов."
        return
    fi

    for test_input in "$TESTS_DIR"/neg_*_args.txt; do
        echo "$test_input"
        test_name=$(basename "$test_input" "_in.txt")
        test_input_file="${test_input/_args.txt/_in_file.txt}"
        test_input_bin_file="${test_input/_args.txt/_in.bin}"

        echo "Test: $test_name"

        chmod +x "$SCRIPTS_DIR/neg_case.sh"
        "$SCRIPTS_DIR/neg_case.sh" "$test_input" "$test_output" "$test_input_file" "$test_input_bin_file"
        result=$?

        if [[ $result -eq 0 ]]; then
            echo "Пройдено"
            passed_tests=$((passed_tests + 1))
        else
            echo "Провалено"
            failed_tests=$((failed_tests + 1))
        fi
    done
}

run_pos_tests
run_neg_tests

echo "========================================"
echo "Всего тестов: $((passed_tests + failed_tests))"
echo "Пройдено: $passed_tests"
echo "Провалено: $failed_tests"
echo "========================================"

exit $failed_tests
