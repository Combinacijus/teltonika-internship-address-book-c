## Build

```bash
gcc address_book.c address_linked_list.c -o address_book -I../include && ./address_book
```

## Setup

Link csv file to $HOME
```bash
ln -s "$(pwd)/addresses.csv" ~/addresses.csv
```

## Vagrind

```bash
gcc -g ./src/address_book.c ./src/address_linked_list.c ./src/utils.c -o ./bin/address_book  -I./include && valgrind --leak-check=yes --track-fds=yes ./bin/address_book
```