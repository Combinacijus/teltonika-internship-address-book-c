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

    load_address_book(&book, "addresses.csv");
    print_address_book(book);
    // remove_contact(&book, 2);
    
    struct Contact con2 = create_contact("AAAAA", "SSSS", "EEE@gmail.com", "+9999");
    // get_contact_by_index(book, 4, &con2);
    // insert_contact(&book, 1, con2);
    // insert_contact(&book, 1, con2);
    struct Contact con3 = create_contact("11111", "4445", "5456@gmail.com", "+768");
    insert_contact(&book, 4, con3);
    print_address_book(book);

    // struct Contact con = {0};
    // printf("--BY INDEX--\n");
    // get_address_by_ind(book, 2, &con);
    // print_contact(con);

    // printf("--BY NAME--\n");
    // if (get_contact_by(book, "as", SEARCH_BY_NAME, &con))
    //     print_contact(con);

    // printf("--BY SURNAME--\n");
    // if (get_contact_by(book, "as", SEARCH_BY_SURNAME, &con))
    //     print_contact(con);

    // printf("--BY EMAIL--\n");
    // if (get_contact_by(book, "outlook", SEARCH_BY_EMAIL, &con))
    //     print_contact(con);

    // printf("--BY NUMBER--\n");
    // if (get_contact_by(book, "+37069984521", SEARCH_BY_NUMBER, &con))
    //     print_contact(con);

    delete_address_book(&book);

    return 0;
}
