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
gcc -g ./src/address_book.c -o ./bin/address_book ./src/address_linked_list.c -I./include && valgrind --leak-check=yes ./bin/address_book
```