#ifndef LINKED_LIST_H
#define LINKED_LIST_H

struct Contact {
    char name[32];
    char surname[32];
    char email[64];
    char number[16];
};

struct AddressBook {
    struct Contact contact;
    struct AddressBook *next;
};

struct Contact create_contact(char name[], char surname[], char email[], char number[]);
void print_contact(struct Contact contact);
void add_contact(struct AddressBook **book, struct Contact contact);
void load_address_book(struct AddressBook **book, char filename[]);
void print_address_book(const struct AddressBook *book);
void delete_address_book(struct AddressBook **book);

#endif // LINKED_LIST_H
