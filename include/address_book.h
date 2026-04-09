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


struct AddressList *address_book_create(void);
void address_book_destroy(struct AddressList **book);
void address_book_clear(struct AddressList *book);

int address_book_add(struct AddressList *book, const struct Contact *contact);
int address_book_insert(struct AddressList *book, const size_t ind, const struct Contact *contact);
int address_book_remove(struct AddressList *book, const size_t ind);
int address_book_get_by_index(const struct AddressList *book, const size_t ind, struct Contact *contact);
int address_book_get_by(const struct AddressList *book, const char *search_str, enum SearchField search_field, struct AddressList *list_match);
int address_book_load(struct AddressList *book, const char *filename);
int address_book_save(const struct AddressList *book, const char *filename);

#endif // ADDRESS_BOOK_H
