#include <stdio.h>
#include "address_book.h"
#include "ui.h"

int main(void)
{
    struct AddressNode *book = NULL;
    const char filename[] = "addresses.csv";

    address_book_load(&book, filename);
    ui_run(&book, filename);
    address_book_free(&book);
    
    return 0;
}
