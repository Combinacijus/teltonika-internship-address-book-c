#ifndef ADDRESS_LINKED_LIST_H
#define ADDRESS_LINKED_LIST_H

struct Contact {
    char name[32];
    char surname[32];
    char email[64];
    char number[16];
};

struct AddressNode {
    struct Contact contact;
    struct AddressNode *next;
};

struct Contact create_contact(char name[], char surname[], char email[], char number[]);
void print_contact(struct Contact contact);
void add_contact(struct AddressNode **book, struct Contact contact);
void load_address_book(struct AddressNode **book, char filename[]);
void print_address_book(const struct AddressNode *book);
void delete_address_book(struct AddressNode **book);
int get_address_by_ind(struct AddressNode *book, int ind, struct Contact *contact);
int get_address_by_name(struct AddressNode *book, char name[], struct Contact *contact);

#endif // LINKED_LIST_H
