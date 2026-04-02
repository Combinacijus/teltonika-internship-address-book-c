#include <stdio.h>
#include "address_book.h"
#include "ui.h"

int main(void)
{
    const char filename[] = "addresses.csv"; printf("%s\n", filename);
    struct AddressNode *book = NULL;
    
    address_book_load(&book, filename);
    
    // struct Contact contact = create_contact("MyName", "Surname", "this.is.an.email@gmail.com", "+370894587765");
    // if (create_contact_from_input(&contact))
    //     address_book_insert(&book, 4, &contact);

    // address_book_save(book, filename);
    print_address_book(book);
    address_book_free(&book);

    return 0;
}
