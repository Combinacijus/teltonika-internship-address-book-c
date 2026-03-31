#!/usr/bin/env bash
# Watches a C file, recompiles it, and runs the program when source code is saved

FILE="autorunner" # C file namme without extension

run_test() {
    echo "       -------- $(date +'%H:%M:%S') --------"
    gcc "${FILE}.c" -o "${FILE}" -Wall -Wextra -pedantic -Warray-bounds -O2 && ./"${FILE}"
    echo -n "---"
}

run_test
while inotifywait -e close_write "${FILE}.c" >/dev/null 2>&1; do
    run_test
done