#include <stdio.h>
#include "address_book.h"
#include "ui.h"

int main(void)
{
    struct AddressNode *book = NULL;
    const char filename[] = "addresses.csv";
    address_book_load(&book, filename);

    ui_run(&book, filename);
    

    // struct Contact contact = create_contact("MyName", "Surname", "this.is.an.email@gmail.com", "+370894587765");
    // if (ui_create_contact_from_input(&contact))
    //     address_book_insert(&book, 4, &contact);

    // address_book_save(book, filename);
    // ui_print_address_book(book);

    address_book_free(&book);

    return 0;
}
