#!/usr/bin/env bash

BIN=./bin/main
TMP=valgrind_leak_check.log

# SIGS=(
#   SIGKILL
# )

SIGS=(
  SIGINT SIGTERM SIGQUIT SIGKILL SIGSTOP SIGCONT
  SIGHUP SIGPIPE SIGALRM SIGUSR1 SIGUSR2
  SIGCHLD SIGTSTP SIGTTIN SIGTTOU
  SIGSEGV SIGABRT SIGFPE SIGILL SIGBUS SIGTRAP
  SIGVTALRM SIGPROF SIGXCPU SIGXFSZ
  SIGPOLL SIGSYS SIGURG SIGWINCH
  SIGPWR
)

LEAKS=()
NO_LEAKS=()
TIMEOUTS=()

echo "=== Running signal leak tests ==="
echo

#                 -Werror
gcc -g -Wall -Wextra ./src/main.c ./src/contact.c ./src/address_book.c ./src/address_list.c ./src/ui.c ./src/signal_state.c ./src/utils.c -o ./bin/main -I./include

for sig in "${SIGS[@]}"; do
    sig_num=$(kill -l "$sig" 2>/dev/null)

    printf "→ Testing %-8s (%2s) ... " "$sig" "$sig_num"

    valgrind --leak-check=full --show-leak-kinds=all \
             "$BIN" &> "$TMP" &
    vp=$!

    sleep 0.1
    kill -s "$sig" "$vp" 2>/dev/null

    for _ in {1..30}; do
        kill -0 "$vp" 2>/dev/null || break
        sleep 0.1
    done

    if kill -0 "$vp" 2>/dev/null; then
        kill -9 "$vp" 2>/dev/null
        wait "$vp" 2>/dev/null
        echo "TIMEOUT"
        TIMEOUTS+=("$sig ($sig_num)")
        continue
    fi

    wait "$vp" 2>/dev/null

    if grep -qE "still reachable: [^0]" "$TMP"; then
        echo "LEAK"
        LEAKS+=("$sig ($sig_num)")
    else
        echo "NO LEAK"
        NO_LEAKS+=("$sig ($sig_num)")
    fi
done


SUMMARY_FILE=./log/leaks_summary.txt
mkdir -p ./log

{
    echo
    echo "===== SUMMARY ====="

    echo
    echo "LEAK:"
    for s in "${LEAKS[@]}"; do echo "  $s"; done

    echo
    echo "NO LEAK:"
    for s in "${NO_LEAKS[@]}"; do echo "  $s"; done

    if ((${#TIMEOUTS[@]})); then
        echo
        echo "TIMEOUT:"
        for s in "${TIMEOUTS[@]}"; do echo "  $s"; done
    fi
} | tee "$SUMMARY_FILE"

rm -f "$TMP"
