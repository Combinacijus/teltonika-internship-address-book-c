#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <address_linked_list.h>


int main(void)
{
    const char filename[] = "addresses.csv";
    struct AddressNode *book = NULL;
    
    load_address_book(&book, filename);

    // struct Contact contact = create_contact("MyName", "Surname", "this.is.an.email@gmail.com", "+370894587765");
    // add_contact(&book, contact);
    
    // printf("--BY NAME--\n");
    // if (get_contact_by(book, "as", SEARCH_BY_NAME, &con))
    //     print_contact(con);
    
    struct Contact con4 = {0};
    if (create_contact_from_input(&con4)) {
        add_contact(&book, con4);
    }

    // print_address_book(book);
    save_address_book(book, filename);
    delete_address_book(&book);

    return 0;
}
