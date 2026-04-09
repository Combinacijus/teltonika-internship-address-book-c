## Setup

```bash
ln -s "$(pwd)/data/addresses.csv" ~/addresses.csv
```

## Build and run

```bash
make all && ./build/bin/addressbook
```

## Vagrind

```bash
make all && valgrind --leak-check=full --track-fds=yes ./build/bin/addressbook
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