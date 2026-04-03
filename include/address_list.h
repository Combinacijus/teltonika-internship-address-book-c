#ifndef ADDRESS_LIST_H
#define ADDRESS_LIST_H

#include "contact.h"

struct AddressNode {
    struct Contact contact;
    struct AddressNode *next;
};

enum SearchField {
    SEARCH_BY_INDEX,
    SEARCH_BY_NAME,
    SEARCH_BY_SURNAME,
    SEARCH_BY_EMAIL,
    SEARCH_BY_NUMBER,
    SEARCH_FIELD_COUNT
};

extern const char *search_field_str[SEARCH_FIELD_COUNT];

int list_add(struct AddressNode **book, const struct Contact *contact);
int list_insert(struct AddressNode **book, const int ind, const struct Contact *contact);
int list_remove(struct AddressNode **book, const int ind);
int list_get_by_index(struct AddressNode *book, const int ind, struct Contact *contact);
int list_get_by(const struct AddressNode *book, const char *search_str, enum SearchField search_field, struct AddressNode **book_match);
void list_free(struct AddressNode **book);

#endif // ADDRESS_LIST_H
