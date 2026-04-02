#include "ui.h"
#include "utils.h"
#include <string.h>

int create_contact_from_input(struct Contact *contact)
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
        printf("create_contact_from_input() some fields are empty. Ignoring\n");
        return 0;
    }

    return 1;
}

void print_contact(const struct Contact *contact)
{
    printf("Name:    %s\n", contact->name);
    printf("Surname: %s\n", contact->surname);
    printf("Email:   %s\n", contact->email);
    printf("Number:  %s\n", contact->number);
}

void print_address_book(const struct AddressNode *book) {
    printf("\n ---- Address Book ----\n");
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
