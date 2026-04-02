#ifndef UI_H
#define UI_H
#include "contact.h"
#include "address_list.h"

int create_contact_from_input(struct Contact *contact);
void print_contact(const struct Contact *contact);
void print_address_book(const struct AddressNode *book);

#endif // UI_H