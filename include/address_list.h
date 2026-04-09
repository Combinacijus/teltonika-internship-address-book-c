#ifndef ADDRESS_LIST_H
#define ADDRESS_LIST_H

#include "contact.h"
#include <stddef.h>

struct AddressList;

/* Index is 1-based: valid range is [1 .. size] or [1 .. size+1] for insert() */

struct AddressList *address_list_create(void);
void address_list_destroy(struct AddressList **book);
void address_list_clear(struct AddressList *book);

int address_list_add(struct AddressList *book, const struct Contact *contact);
int address_list_insert(struct AddressList *book, size_t ind, const struct Contact *contact);
int address_list_remove(struct AddressList *book, size_t ind);
int address_list_get_by_index(const struct AddressList *book, size_t ind, struct Contact *out);
size_t address_list_size(const struct AddressList *book);

#endif // ADDRESS_LIST_H
