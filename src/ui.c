#include "ui.h"
#include "utils.h"
#include "address_book.h"
#include "signal_state.h"
#include "rc.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

int book_modified = 0;

void ui_run(struct AddressNode **book, const char *filename)
{
    int running = 1;
    while (running) {
        if (signal_should_exit()) {
            ui_exit(*book, filename);
            break;
        }
        ui_print_menu();
        running = ui_handle_choice(book, filename);
    }
}

void ui_exit(struct AddressNode *book, const char *filename)
{
    if (book_modified && ui_prompt_yes_no("Save address book before exiting?"))
        ui_address_book_save(book, filename);
}

void ui_print_menu() {
    printf("\n---------------------- ADDRESS BOOK ----------------------\n");
}

int ui_handle_choice(struct AddressNode **book, const char *filename) {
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
            ui_address_book_print_by_selector(*book);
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
            ui_address_book_save(*book, filename);
            break;
        case 'V':
            ui_print_address_book(*book);
            break;
        case 'Q':
            printf("QUIT [%c]\n", cmd);
            ui_exit(*book, filename);
            return 0;
        case '\0':
            if (signal_should_exit()) {
                ui_exit(*book, filename);
                return 0;
            }
            break;
        default:
            if (signal_should_exit()) {
                ui_exit(*book, filename);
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

void ui_print_address_book(const struct AddressNode *book) {
    int i = 0;
    const struct AddressNode *head = book;
    while (head) {
        i++;
        const struct Contact *c = &head->contact;
        // Lithaunian letters are 2 bytes which makes padding wrong
        printf("%3d. %20s %25s %40s %20s\n", i, c->name, c->surname, c->email, c->number);
        head = head->next;
    }

    if (i == 0) {
        printf("~ Address book is empty ~\n");
    }
}

void ui_address_book_add(struct AddressNode **book)
{
    struct Contact c = {0};
    if (ui_create_contact_from_input(&c)) {
        printf("Contact added\n");
        ui_print_contact(&c);
        address_book_add(book, &c);
        book_modified = 1;
    }
}

void ui_address_book_insert(struct AddressNode **book)
{
    int ind = 0;
    if (ui_read_int_persistent("Insert at #: ", &ind)) {
        struct Contact c = {0};
        if (ui_create_contact_from_input(&c)) {
            address_book_insert(book, ind, &c);
            printf("Contact inserted at #%d\n", ind);
            book_modified = 1;
        } else {
            printf("Invalid contact, discarding!");
        }
    } else {
        printf("Discarded");
    }
}

void ui_address_book_remove(struct AddressNode **book)
{
    int ind = 0;
    if (ui_read_int_persistent("Remove address #", &ind)) {
        address_book_remove(book, ind);
        book_modified = 1;
    }
}

void ui_address_book_print_by_selector(struct AddressNode *book)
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
                    struct AddressNode *book_match = NULL;
                    if (RC_OK == address_book_get_by(book, search_str, cmd, &book_match))
                        ui_print_address_book(book_match);
                    else
                        printf("No contacts found\n");
                    address_book_free(&book_match);
                }
                break;
            default:
                printf("Aborted");
        }
    }
}

void ui_address_book_print_by_index(struct AddressNode *book)
{
    int ind;
    if (ui_read_int_persistent("Print address by index #", &ind))
    {
        struct Contact contact = {0};
        if (RC_OK == address_book_get_by_index(book, ind, &contact))
            ui_print_contact(&contact);
        else
            printf("Contact not found.\n");
    }
}

void ui_address_book_load(struct AddressNode **book, const char *filename)
{
    if (ui_prompt_yes_no("This will discard current address book. Continue?")) {
        address_book_free(book);
        address_book_load(book, filename);
    } else {
        printf("Canceled\n");
    }
}

void ui_address_book_save(struct AddressNode *book, const char *filename)
{
    if (ui_prompt_yes_no("Overwrite current file?")) {
        address_book_save(book, filename);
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
