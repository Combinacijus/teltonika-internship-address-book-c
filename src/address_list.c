#include "address_list.h"
#include "rc.h"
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

int list_add(struct AddressNode **book, const struct Contact *contact)
{
    if (!contact)
        return RC_NULL_PTR;

    struct AddressNode *new_node = malloc(sizeof(*new_node));
    if (!new_node)
        return RC_NO_MEMORY;

    new_node->contact = *contact;
    new_node->next = NULL;

    if (!*book) {
        *book = new_node;
        return RC_OK;
    }

    struct AddressNode *head = *book;
    while (head->next) {
        head = head->next;
    }
    head->next = new_node;

    return RC_OK;
}

int list_insert(struct AddressNode **book, const int ind, const struct Contact *contact)
{
    if (!*book && ind != 1)
        return RC_INVALID_ARG;

    struct AddressNode *new_node = malloc(sizeof(*new_node));
    if (!new_node) {
        return RC_NO_MEMORY;
    }
    new_node->contact = *contact;
    new_node->next = NULL;

    if (!*book && ind == 1)
    {
        *book = new_node;
        return RC_OK;
    }

    if (ind == 1) {
        new_node->next = *book;
        *book = new_node;
        return RC_OK;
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
            return RC_OK;
        }

        prev = head;
        head = head->next;
    }

    if (i + 1 == ind) {
        new_node->next = NULL;
        prev->next = new_node;
        return RC_OK;
    } else {
        free(new_node);
        return RC_OUT_OF_RANGE;
    }
}

int list_remove(struct AddressNode **book, const int ind)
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

    if (!found)
        return RC_OUT_OF_RANGE;
    return RC_OK;
}

int list_get_by_index(struct AddressNode *book, const int ind, struct Contact *contact)
{
    if (!book || ind < 1)
        return RC_OUT_OF_RANGE;

    struct AddressNode *head = book;
    int i;
    for (i = 1; i < ind; i++)
    {
        if (head->next) {
            head = head->next;
        }else{
            fflush(stdout);
            return RC_OUT_OF_RANGE;
        }
    }

    *contact = head->contact;
    return RC_OK;
}

int list_get_by(const struct AddressNode *book, const char *search_str, enum SearchField search_field, struct AddressNode **book_match)
{
    int found = 0;

    if (!book)
        return RC_OUT_OF_RANGE;

    if (!search_str || strlen(search_str) == 0)
        return RC_INVALID_ARG;

    const struct AddressNode *head = book;
    while (head) {
        const char *str = NULL;
        switch (search_field){
            case SEARCH_BY_NAME:
                str = head->contact.name;
                break;
            case SEARCH_BY_SURNAME:
                str = head->contact.surname;
                break;
            case SEARCH_BY_EMAIL:
                str = head->contact.email;
                break;
            case SEARCH_BY_NUMBER: 
                str = head->contact.number;
                break;
            default:
                return RC_INVALID_ARG;
        }

        if (str && strstr(str, search_str))
        {
            list_add(book_match, &head->contact);
            found = 1;
        }
        head = head->next;
    }

    if (found)
        return RC_OK;
    else
        return RC_NOT_FOUND;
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