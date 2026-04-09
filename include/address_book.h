#ifndef ADDRESS_BOOK_H
#define ADDRESS_BOOK_H

#include "address_list.h"

enum SearchField {
    SEARCH_BY_INDEX,
    SEARCH_BY_NAME,
    SEARCH_BY_SURNAME,
    SEARCH_BY_EMAIL,
    SEARCH_BY_NUMBER,
    SEARCH_FIELD_COUNT
};

extern const char *search_field_str[SEARCH_FIELD_COUNT];

int address_book_add(struct AddressNode **book, const struct Contact *contact);
int address_book_insert(struct AddressNode **book, const int ind, const struct Contact *contact);
int address_book_remove(struct AddressNode **book, const int ind);
int address_book_get_by_index(const struct AddressNode *book, const int ind, struct Contact *contact);
int address_book_get_by(const struct AddressNode *book, const char *search_str, enum SearchField search_field, struct AddressNode **book_match);

int address_book_load(struct AddressNode **book, const char *filename);
int address_book_save(const struct AddressNode *book, const char *filename);
void address_book_free(struct AddressNode **book);

#endif // ADDRESS_BOOK_H
