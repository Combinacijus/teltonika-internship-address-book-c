#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <signal.h>
#include "address_book.h"
#include "ui.h"
#include "signal_state.h"

int main(void)
{
    struct AddressNode *book = NULL;
    const char filename[] = "addresses.csv";
    
    signal_state_init();
    address_book_load(&book, filename);
    ui_run(&book, filename);
    address_book_free(&book);

    return 0;
}
