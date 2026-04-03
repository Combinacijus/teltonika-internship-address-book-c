## Setup

```bash
ln -s "$(pwd)/data/addresses.csv" ~/addresses.csv
```

## Build and run

```bash
gcc -g -Wall -Wextra -Werror ./src/main.c ./src/contact.c ./src/address_book.c ./src/address_list.c ./src/ui.c ./src/signal_state.c ./src/utils.c -o ./bin/main -I./include && ./bin/main
```

## Vagrind

```bash
gcc -g -Wall -Wextra -Werror ./src/main.c ./src/contact.c ./src/address_book.c ./src/address_list.c ./src/ui.c ./src/signal_state.c ./src/utils.c -o ./bin/main -I./include && valgrind --leak-check=full --track-fds=yes ./bin/main
```

## Signals

Auto check all signals [check summary](./logs/leaks_summary_1.txt)
```bash
./scritps/sig_leak_check.bash
```

Manual:
```bash
kill -SIGPWR $(pgrep -f 'valgrind.*./bin/main')
kill -SIGKILL $(pgrep -f './bin/main')
```

# Notes

- How to handle signals [docs/notes_on_signals.md](./docs/notes_on_signals.md)