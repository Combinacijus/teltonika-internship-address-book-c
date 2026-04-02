#!/usr/bin/env bash
# Automatically rebuild and run C project on save.

PROJECT_ROOT="$(dirname "$(dirname "$(realpath "$0")")")"
SRC_DIR="$PROJECT_ROOT/src"
INC_DIR="$PROJECT_ROOT/include"
BIN_DIR="$PROJECT_ROOT/bin"

MAIN_FILE="address_book"   # main.c should be src/address_book.c

mkdir -p "$BIN_DIR"

# Collect all .c files except autorunner_dev.c
FILES_C=()
for f in "$SRC_DIR"/*.c; do
    [[ "$f" == *autorunner_dev.c ]] && continue
    FILES_C+=("$f")
done

# Build list of watched files
WATCHED=("${FILES_C[@]}")

# Add headers
for h in "$INC_DIR"/*.h; do
    [[ -f "$h" ]] && WATCHED+=("$h")
done

run_test() {
    clear
    echo "--------------Autorunner Rebuilding ($(date +'%H:%M:%S')) --------------"

    gcc "${FILES_C[@]}" \
        -o "$BIN_DIR/$MAIN_FILE" \
        -Wall -Wextra -Werror -pedantic -Warray-bounds -O2 \
        -I"$INC_DIR"

    if [[ $? -eq 0 ]]; then
        echo "Build successful. Running:"
        echo "---------------- Autorunner Build Successful ----------------"
        "$BIN_DIR/$MAIN_FILE"
        echo "---------------- Autorunner Waiting For Save -----------------"

    else
        echo "Build failed."
    fi

    # echo "Watching for changes..."
}

run_test

while inotifywait -qq -e close_write "${WATCHED[@]}"; do
    run_test
done