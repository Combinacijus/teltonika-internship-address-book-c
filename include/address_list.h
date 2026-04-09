#ifndef ADDRESS_LIST_H
#define ADDRESS_LIST_H

#include "contact.h"

struct AddressNode {
    struct Contact contact;
    struct AddressNode *next;
};

int list_add(struct AddressNode **book, const struct Contact *contact);
int list_insert(struct AddressNode **book, const int ind, const struct Contact *contact);
int list_remove(struct AddressNode **book, const int ind);
int list_get_by_index(struct AddressNode *book, const int ind, struct Contact *contact);
void list_free(struct AddressNode **book);

#endif // ADDRESS_LIST_H
