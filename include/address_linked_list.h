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

enum SearchField {
    SEARCH_BY_NAME,
    SEARCH_BY_SURNAME,
    SEARCH_BY_EMAIL,
    SEARCH_BY_NUMBER
};

struct Contact create_contact(const char *name, const char *surname, const char *email, const char *number);
int create_contact_from_input(struct Contact *contact);
void print_contact(const struct Contact contact);
void add_contact(struct AddressNode **book, const struct Contact contact);
void insert_contact(struct AddressNode **book, const int ind, const struct Contact contact);
void remove_contact(struct AddressNode **book, const int ind);
int get_contact_by_index(struct AddressNode *book, const int ind, struct Contact *contact);
int get_contact_by(const struct AddressNode *book, const char *needle, enum SearchField search_field, struct Contact *contact);
void load_address_book(struct AddressNode **book, const char *filename);
void save_address_book(const struct AddressNode *book, const char *filename);
void print_address_book(const struct AddressNode *book);
void delete_address_book(struct AddressNode **book);

#endif // LINKED_LIST_H
