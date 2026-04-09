#include "ui.h"
#include "utils.h"
#include "address_book.h"
#include "signal_state.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

int book_modified = 0;

void ui_run(struct AddressList *book, const char *filename)
{
    int running = 1;
    while (running) {
        if (signal_should_exit()) {
            ui_exit(book, filename);
            break;
        }
        ui_print_menu();
        running = ui_handle_choice(book, filename);
    }
}

void ui_exit(struct AddressList *book, const char *filename)
{
    if (book_modified && ui_prompt_yes_no("Save address list before exiting?"))
        ui_address_book_save(book, filename);
}

void ui_print_menu() {
    printf("\n---------------------- ADDRESS BOOK ----------------------\n");
}

int ui_handle_choice(struct AddressList *book, const char *filename) {
    printf("[A]dd [I]nsert [R]emove [F]ind [L]oad [S]ave [V]iew [Q]uit\n> ");
    fflush(stdout);

    char c[2] = {0};
    safe_fgets(c, sizeof(c), stdin);
    // discard_stdin_line();
    char cmd = toupper(c[0]);
    switch (cmd) {
        case 'A':
            ui_address_book_add(book);
            break;
        case 'F':
            ui_address_book_print_by_selector(book);
            break;
        case 'I':
            ui_address_book_insert(book);
            break;
        case 'L':
            ui_address_book_load(book, filename);
            break;
        case 'R':
            ui_address_book_remove(book);
            break;
        case 'S':
            ui_address_book_save(book, filename);
            break;
        case 'V':
            ui_print_address_book(book);
            break;
        case 'Q':
            printf("QUIT [%c]\n", cmd);
            ui_exit(book, filename);
            return 0;
        case '\0':
            if (signal_should_exit()) {
                ui_exit(book, filename);
                return 0;
            }
            break;
        default:
            if (signal_should_exit()) {
                ui_exit(book, filename);
                return 0;
            } else {
                if (isalnum(cmd))
                    printf("Invalid Choice [%c]\n", cmd);
                else
                    printf("Invalid Choice [%d]\n", (int)cmd);  // if cmd=27 it breaks the terminal
            }
    }

    return 1;
}

int ui_create_contact_from_input(struct Contact *contact)
{
    printf("\n ---- Create Contact From Input ----\n");
    printf("Enter name: ");
    safe_fgets(contact->name, sizeof(contact->name), stdin);
    printf("Enter surname: ");
    safe_fgets(contact->surname, sizeof(contact->surname), stdin);
    printf("Enter email: ");
    safe_fgets(contact->email, sizeof(contact->email), stdin);
    printf("Enter number: ");
    safe_fgets(contact->number, sizeof(contact->number), stdin);
    printf("\n");

    contact->name[strcspn(contact->name, "\n")] = '\0';
    contact->surname[strcspn(contact->surname, "\n")] = '\0';
    contact->email[strcspn(contact->email, "\n")] = '\0';
    contact->number[strcspn(contact->number, "\n")] = '\0';

    if (!is_contact_valid(contact)) {
        printf("ui_create_contact_from_input() some fields are empty. Ignoring\n");
        return 0;
    }

    book_modified = 1;
    return 1;
}

void ui_print_contact(const struct Contact *contact)
{
    printf("Name:    %s\n", contact->name);
    printf("Surname: %s\n", contact->surname);
    printf("Email:   %s\n", contact->email);
    printf("Number:  %s\n", contact->number);
}

void ui_print_address_book(const struct AddressList *book) {
    size_t n = address_list_size(book);
    printf("n = %lu\n", n);

    for (size_t i = 1; i <= n; i++) {
        struct Contact c;

        if (address_book_get_by_index(book, i, &c) == 0)
            printf("%3ld. %20s %25s %40s %20s\n", i, c.name, c.surname, c.email, c.number);
    }

    if (n == 0)
        printf("~ Address list is empty ~\n");
}

void ui_address_book_add(struct AddressList *book)
{
    struct Contact c = {0};
    if (ui_create_contact_from_input(&c)) {
        printf("Contact added\n");
        ui_print_contact(&c);
        address_book_add(book, &c);
        book_modified = 1;
    }
}

void ui_address_book_insert(struct AddressList *book)
{
    int tmp;
    if (ui_read_int_persistent("Insert at #: ", &tmp)) {
        size_t ind = (size_t)tmp;
        if (ind < 1 || ind > address_list_size(book) + 1) {
            printf("Out of range index, discarding!");
            return;
        }
        struct Contact c = {0};
        if (ui_create_contact_from_input(&c)) {
            if (address_book_insert(book, ind, &c) == 0) {
                printf("Contact inserted at #%lu\n", ind);
                book_modified = 1;
            }
        } else {
            printf("Invalid contact, discarding!");
        }
    } else {
        printf("Discarded");
    }
}

void ui_address_book_remove(struct AddressList *book)
{
    int tmp = 0;
    if (ui_read_int_persistent("Remove address #", &tmp)) {
        size_t ind = (size_t)tmp;
        address_book_remove(book, ind);
        book_modified = 1;
    }
}

void ui_address_book_print_by_selector(struct AddressList *book)
{
    printf("Find first by: ");
    for (int i = 0; i < SEARCH_FIELD_COUNT - 1; i++)
        printf("[%d] %s,  ", i + 1, search_field_str[i]);
    printf("[%d] %s", SEARCH_FIELD_COUNT, search_field_str[SEARCH_FIELD_COUNT - 1]);
    printf(", [Q] Back\n");

    int cmd;
    if (ui_read_int_persistent("> ", &cmd)) {
        cmd--;
        char search_str[64] = {0};

        switch (cmd) {
            case SEARCH_BY_INDEX:
                ui_address_book_print_by_index(book);
                break;
            case SEARCH_BY_NAME:
            case SEARCH_BY_SURNAME:
            case SEARCH_BY_EMAIL:
            case SEARCH_BY_NUMBER:
                printf("%s search phrase:\n> ", search_field_str[cmd]);                
                if (safe_fgets(search_str, sizeof(search_str), stdin)) {
                    struct AddressList *list_match = address_book_create();
                    if (address_book_get_by(book, search_str, cmd, list_match) == 0)
                        ui_print_address_book(list_match);
                    else
                        printf("No contacts found\n");
                    address_book_destroy(&list_match);
                }
                break;
            default:
                printf("Aborted");
        }
    }
}

void ui_address_book_print_by_index(struct AddressList *book)
{
    int tmp;
    if (ui_read_int_persistent("Print address by index #", &tmp))
    {
        size_t ind = (int)tmp;
        struct Contact contact = {0};
        if (address_book_get_by_index(book, ind, &contact) == 0)
            ui_print_contact(&contact);
        else
            printf("Contact not found.\n");
    }
}

void ui_address_book_load(struct AddressList *book, const char *filename)
{
    if (ui_prompt_yes_no("This will discard current address list. Continue?")) {
        address_book_clear(book);
        if (address_book_load(book, filename) == 0)
            printf("Address Book Loaded %s\n", filename);
    } else {
        printf("Canceled\n");
    }
}

void ui_address_book_save(struct AddressList *book, const char *filename)
{
    if (ui_prompt_yes_no("Overwrite current file?")) {
        if (address_book_save(book, filename) == 0)
            printf("Address Book Saved %s\n", filename);
    } else {
        printf("Canceled\n");
    }
}

int ui_read_int(const char *prompt, int *out)
{
    char buf[32];

    printf("%s", prompt);

    if (!fgets(buf, sizeof buf, stdin)) // EOF (Ctrl+D)
        return -1; 

    if (toupper(buf[0]) == 'Q')
        return -1;

    if (sscanf(buf, "%d", out) == 1)
        return 1;

    return 0;
}

int ui_read_int_persistent(const char *prompt, int *out)
{
    for (;;) {
        int result = ui_read_int(prompt, out);

        if (result == 1)
            return 1;

        if (result == -1)
            return 0;

        printf("Not a number!\n");
    }
}

int ui_prompt_yes_no(const char *prompt)
{
    char buf[16];

    for (;;) {
        printf("%s [Y/N]: ", prompt);
        
        if (!fgets(buf, sizeof buf, stdin)) // EOF (Ctrl+D)
        return 0;
        
        if (toupper(buf[0]) == 'Y')
        return 1;
        
        if (toupper(buf[0]) == 'N')
        return 0;
    }
    return 0;
}
