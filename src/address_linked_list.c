#include "address_linked_list.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


struct Contact create_contact(char name[], char surname[], char email[], char number[])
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

void print_contact(struct Contact contact)
{
    printf("Name:    %s\n", contact.name);
    printf("Surname: %s\n", contact.surname);
    printf("Email:   %s\n", contact.email);
    printf("Number:  %s\n", contact.number);
}

void add_contact(struct AddressNode **book, struct Contact contact)
{
    struct AddressNode *new_node = malloc(sizeof(struct AddressNode));
    if (new_node == NULL) {
        perror("Address book");
        return;
    }
    new_node->contact = contact;
    new_node->next = NULL;

    if (*book == NULL) {
        *book = new_node;
        return;
    }

    struct AddressNode *head = *book;
    while (head->next != NULL) {
        head = head->next;
    }
    head->next = new_node;
}

void load_address_book(struct AddressNode **book, char filename[])
{
    // printf("\n ---- Load Address Book ----\n");
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror(filename);
        return;
    }

    char buf[256] = {0};
    int i = 0;
    while (fgets(buf, sizeof(buf) - 1, fp)) {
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

void print_address_book(const struct AddressNode *book) {
    printf("\n ---- Address Book ----\n");
    int i = 0;
    const struct AddressNode *head = book;
    while (head != NULL) {
        i++;
        struct Contact c = head->contact;
        // Lithaunian letters are 2 bytes which makes padding wrong
        printf("%3d. %20s %25s %40s %20s\n", i, c.name, c.surname, c.email, c.number);
        head = head->next;
    }

    if (i == 0) {
        printf("~ Address book is empty ~\n");
    }
}

void delete_address_book(struct AddressNode **book)
{
    struct AddressNode *head = *book;
    while (head != NULL) {
        struct AddressNode *next = head->next;
        free(head);
        head = next;
    }

    *book = NULL;
}

int get_address_by_ind(struct AddressNode *book, int ind, struct Contact *contact)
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

    // printf("Contact #%d\n", i);
    // print_contact(head->contact);
    *contact = head->contact;

    return 1;
}

int get_address_by_name(struct AddressNode *book, char name[], struct Contact *contact)
{
    if (!book){
        return 0;
    }

    if (!name || strlen(name) == 0){
        fprintf(stderr, "Invalid arguments to get_address_by_name\n");
        return 0;
    }

    struct AddressNode *head = book;
    while (head != NULL) {
        if (head->contact.name)
        {
            if (strstr(head->contact.name, name))
            {
                *contact = head->contact;
                return 1;
            }
            head = head->next;
        }
    }

    return 0;
}