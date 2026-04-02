#include "address_list.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

const char *search_field_str[SEARCH_FIELD_COUNT] = {
    "Index",
    "Name",
    "Surname",
    "Email",
    "Number"
};


void list_add(struct AddressNode **book, const struct Contact *contact)
{
    if (!contact)
        return;

    struct AddressNode *new_node = malloc(sizeof(*new_node));
    if (!new_node) {
        perror("Address book");
        return;
    }
    new_node->contact = *contact;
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

void list_insert(struct AddressNode **book, const int ind, const struct Contact *contact)
{
    if (!*book && ind != 1)
        return;

    struct AddressNode *new_node = malloc(sizeof(*new_node));
    if (!new_node) {
        perror("list_insert()");
        return;
    }
    new_node->contact = *contact;
    new_node->next = NULL;

    if (!*book && ind == 1)
    {
        *book = new_node;
        return;
    }

    if (ind == 1) {
        new_node->next = *book;
        *book = new_node;
        return;
    } 

    struct AddressNode *head = *book;
    struct AddressNode *prev = NULL;
    int i = 0;
    while (head) {
        i++;
        if (i == ind)
        {
            new_node->next = head;
            prev->next = new_node;
            return;
        }

        prev = head;
        head = head->next;
    }

    if (i + 1 == ind) {
        new_node->next = NULL;
        prev->next = new_node;
        return;
    } else {
        free(new_node);
        fprintf(stderr, "Index out of range list_insert() (%d/%d)", ind, i + 1);
    }
}

void list_remove(struct AddressNode **book, const int ind)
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
        fprintf(stderr, "list_remove(%d) index out of range\n", ind);
    }
}

int list_get_by_index(struct AddressNode *book, const int ind, struct Contact *contact)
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

int list_get_by(const struct AddressNode *book, const char *needle, enum SearchField search_field, struct Contact *contact)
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

void list_free(struct AddressNode **book)
{
    struct AddressNode *head = *book;
    while (head) {
        struct AddressNode *next = head->next;
        free(head);
        head = next;
    }

    *book = NULL;
}