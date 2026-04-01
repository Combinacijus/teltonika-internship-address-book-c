#include "address_linked_list.h"
#include "utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <linux/limits.h>


struct Contact create_contact(const char *name, const char *surname, const char *email, const char *number)
{
    struct Contact contact = {0};
    strncpy(contact.name, name, sizeof(contact.name) - 1);
    strncpy(contact.surname, surname, sizeof(contact.surname) - 1);
    strncpy(contact.email, email, sizeof(contact.email) - 1);
    strncpy(contact.number, number, sizeof(contact.number) - 1);
    contact.name[sizeof(contact.name)-1] = '\0';
    contact.surname[sizeof(contact.surname)-1] = '\0';
    contact.email[sizeof(contact.email)-1] = '\0';
    contact.number[sizeof(contact.number)-1] = '\0';

    return contact;
}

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

    if (contact->name[0] == '\0' || contact->surname[0] == '\0' || contact->email[0] == '\0' || contact->number[0] == '\0') {
        printf("Some fields are empty. Ignoring\n");
        return 0;
    }

    print_contact(*contact);
    return 1;
}

void print_contact(const struct Contact contact)
{
    printf("Name:    %s\n", contact.name);
    printf("Surname: %s\n", contact.surname);
    printf("Email:   %s\n", contact.email);
    printf("Number:  %s\n", contact.number);
}

void add_contact(struct AddressNode **book, const struct Contact contact)
{
    struct AddressNode *new_node = malloc(sizeof(struct AddressNode));
    if (!new_node) {
        perror("Address book");
        return;
    }
    new_node->contact = contact;
    new_node->next = NULL;

    if (!*book) {
        *book = new_node;
        return;
    }

    struct AddressNode *head = *book;
    while (head->next) {
        head = head->next;
    }
    head->next = new_node;
}

void insert_contact(struct AddressNode **book, const int ind, const struct Contact contact)
{
    struct AddressNode *new_node = malloc(sizeof(struct AddressNode));
    if (!new_node) {
        perror("insert_contact()");
        return;
    }
    new_node->contact = contact;
    new_node->next = NULL;

    if (!*book) {
        if (ind == 1) {
            *book = new_node;
        }
        return;
    }

    struct AddressNode *head = *book;
    struct AddressNode *prev = NULL;
    int i = 0;
    while (head || prev) {

        i++;
        if (i == ind)
        {
            if (ind == 1) {
                new_node->next = head;
                *book = new_node;
                return;
            } else {
                new_node->next = head;
                prev->next = new_node;
                return;
            }
        }

        prev = head;
        if (head) {
            head = head->next;
        }
    }
}

void remove_contact(struct AddressNode **book, const int ind)
{
    int found = 0;
    struct AddressNode *head = *book;
    struct AddressNode *prev = NULL;

    int i = 0;
    while (head) {
        struct AddressNode *next = head->next;

        i++;
        if (i == ind) {
            if (!prev) {
                *book = next;
            } else {
                prev->next = next;
            }

            free(head);
            found = 1;
            break;
        }
        prev = head;
        head = next;
    }

    if (!found) {
        fprintf(stderr, "remove_contact(%d) index out of range\n", ind);
    }
}

int get_contact_by_index(struct AddressNode *book, const int ind, struct Contact *contact)
{
    if (!book || ind < 1){
        fprintf(stderr, "Address index out of range (%d out of %d)\n", ind, 0);
        return 0;
    }

    struct AddressNode *head = book;
    int i;
    for (i = 1; i < ind; i++)
    {
        if (head->next) {
            head = head->next;
        }else{
            fflush(stdout);
            fprintf(stderr, "\nAddress index out of range (%d out of %d)\n", ind, i);
            return 0;
        }
    }

    *contact = head->contact;
    return 1;
}

int get_contact_by(const struct AddressNode *book, const char *needle, enum SearchField search_field, struct Contact *contact)
{
    if (!book){
        return 0;
    }

    if (!needle || strlen(needle) == 0){
        fprintf(stderr, "Invalid arguments to get_address_by()\n");
        return 0;
    }

    const struct AddressNode *head = book;
    while (head) {
        const char *haystack = NULL;
        switch (search_field){
            case SEARCH_BY_NAME:
                haystack = head->contact.name;
                break;
            case SEARCH_BY_SURNAME:
                haystack = head->contact.surname;
                break;
            case SEARCH_BY_EMAIL:
                haystack = head->contact.email;
                break;
            case SEARCH_BY_NUMBER: 
                haystack = head->contact.number;
                break;
            default:
                fprintf(stderr, "Invalid search field to get_address_by\n");
                return 0;
        }

        if (haystack && strstr(haystack, needle))
        {
            *contact = head->contact;
            return 1;
        }
        head = head->next;
    }

    return 0;
}

void load_address_book(struct AddressNode **book, const char *filename)
{
    printf("\n ---- Load Address Book ----\n");

    char filepath[PATH_MAX];
    if (filename[0] == '/'){
        snprintf(filepath, sizeof(filepath), "%s", filename);
    }else{
        snprintf(filepath, sizeof(filepath), "%s/%s", getenv("HOME"), filename);
    }

    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        perror(filepath);
        return;
    }

    char buf[256] = {0};
    int i = 0;
    while (fgets(buf, sizeof(buf), fp)) {
        i++;

        if (strchr(buf, '\n') == 0 && !feof(fp)) {
            while (getc(fp) != '\n');
            fprintf(stderr, "Failed to read csv line #%d\n", i);
            continue;
        }

        // printf("BUF: %s", buf);
        #define DELIM ","
        char *name = strtok(buf, DELIM);
        char *surname = strtok(NULL, DELIM);
        char *email = strtok(NULL, DELIM);
        char *number = strtok(NULL, DELIM);

        if (number) {
            number[strcspn(number, "\n")] = 0;
        }

        if (!name || !surname || !email || !number) {
            fprintf(stderr, "Malformed csv line #%d\n", i);
            continue;
        }

        struct Contact c = create_contact(name, surname, email, number);
        add_contact(book, c);

        if (feof(fp)) {
            break;
        }
    }
        
    fclose(fp);
}

void save_address_book(const struct AddressNode *book, const char *filename)
{
    printf("\n ---- Save Address Book ----\n");

    char filepath[PATH_MAX];
    if (filename[0] == '/'){
        snprintf(filepath, sizeof(filepath), "%s", filename);
    }else{
        snprintf(filepath, sizeof(filepath), "%s/%s", getenv("HOME"), filename);
    }

    FILE *fp = fopen(filepath, "w");
    if (!fp) {
        perror(filepath);
        return;
    }

    const struct AddressNode *head = book;
    while (head) {
        const struct Contact *c = &head->contact;
        fprintf(fp, "%s,%s,%s,%s\n", c->name, c->surname, c->email, c->number);
        head = head->next;
    }

    fclose(fp);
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

void delete_address_book(struct AddressNode **book)
{
    struct AddressNode *head = *book;
    while (head) {
        struct AddressNode *next = head->next;
        free(head);
        head = next;
    }

    *book = NULL;
}
