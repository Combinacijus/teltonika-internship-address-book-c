#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <address_linked_list.h>


int main(void)
{
    struct AddressNode *book = NULL;

    // struct Contact contact = create_contact("MyName", "Surname", "this.is.an.email@gmail.com", "+370894587765");
    // add_contact(&book, contact);
    // contact = create_contact("MyName2", "Surname2", "this.is.an.email2@gmail.com", "+370894587765");
    // add_contact(&book, contact);

    load_address_book(&book, "../addresses.csv");
    print_address_book(book);

    struct Contact con = {0};
    // get_address_by_ind(book, 2, &con);
    // print_contact(con);

    printf("BY NAME1\n");
    if (get_address_by_name(book, "E", &con))
        print_contact(con);
    
    if (get_address_by_name(book, "gin", &con))
        print_contact(con);

    if (get_address_by_name(book, "", &con))
        print_contact(con);
    // printf("BY NAME2\n");
    // get_address_by_name(book, "rated", &con);
    // print_contact(con);


    delete_address_book(&book);

    return 0;
}
