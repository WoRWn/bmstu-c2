#!/usr/bin/env bash

cd ./func_tests/scripts || exit
./func_tests.sh -v
rc=$?
cd ../..
lcov --capture --directory . --output-file coverage.info
lcov --summary coverage.info
exit $rc
