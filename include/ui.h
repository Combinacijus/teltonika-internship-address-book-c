#ifndef UI_H
#define UI_H
#include "contact.h"
#include "address_list.h"



void ui_run(struct AddressNode **book, const char *filename);
void ui_exit(struct AddressNode *book, const char *filename);
void ui_print_menu();
int ui_handle_choice(struct AddressNode **book, const char *filename);

int ui_create_contact_from_input(struct Contact *contact);
void ui_print_contact(const struct Contact *contact);
void ui_print_address_book(const struct AddressNode *book);

void ui_address_book_add(struct AddressNode **book);
void ui_address_book_insert(struct AddressNode **book);
void ui_address_book_remove(struct AddressNode **book);
void ui_address_book_print_by_selector(struct AddressNode *book);
void ui_address_book_print_by_index(struct AddressNode *book);
void ui_address_book_load(struct AddressNode **book, const char *filename);
void ui_address_book_save(struct AddressNode *book, const char *filename);

int ui_read_int(const char *prompt, int *out);
int ui_read_int_persistent(const char *prompt, int *out);
int ui_prompt_yes_no();

#endif // UI_H