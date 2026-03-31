#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <address_linked_list.h>


int main(void)
{
    struct AddressBook *book = NULL;
    struct Contact contact = create_contact("MyName", "Surname", "this.is.an.email@gmail.com", "+370894587765");
    add_contact(&book, contact);
    contact = create_contact("MyName2", "Surname2", "this.is.an.email2@gmail.com", "+370894587765");
    add_contact(&book, contact);
    load_address_book(&book, "../addresses.csv");
    print_address_book(book);
    delete_address_book(&book);

    return 0;
}
