## Build and run

```bash
gcc -g -Wall -Wextra -Werror ./src/main.c ./src/contact.c ./src/address_book.c ./src/address_list.c ./src/ui.c ./src/signal_state.c ./src/utils.c -o ./bin/address_book -I./include && ./bin/address_book
```

## Setup

Link csv file to $HOME
```bash
ln -s "$(pwd)/data/addresses.csv" ~/addresses.csv
```

## Vagrind

```bash
gcc -g -Wall -Wextra -Werror ./src/main.c ./src/contact.c ./src/address_book.c ./src/address_list.c ./src/signal_state.c ./src/ui.c ./src/utils.c -o ./bin/address_book -I./include && valgrind --leak-check=full --track-fds=yes ./bin/address_book
```