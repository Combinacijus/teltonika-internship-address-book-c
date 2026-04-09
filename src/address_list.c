#include "address_list.h"
#include <errno.h>
#include <stdlib.h>

struct AddressNode {
    struct Contact contact;
    struct AddressNode *next;
};

int list_add(struct AddressNode **book, const struct Contact *contact)
{
    if (!book || !contact) {
        errno = EINVAL;
        return -1;
    }

    struct AddressNode *new_node = malloc(sizeof(*new_node));
    if (!new_node) {
        errno = ENOMEM;
        return -1;
    }

    new_node->contact = *contact;
    new_node->next = NULL;

    if (!*book) {
        *book = new_node;
        return 0;
    }

    struct AddressNode *head = *book;
    while (head->next) {
        head = head->next;
    }
    head->next = new_node;

    return 0;
}

int list_insert(struct AddressNode **book, const int ind, const struct Contact *contact)
{
    if (!book || !contact) {
        errno = EINVAL;
        return -1;
    }

    if (ind < 1) {
        errno = ERANGE;
        return -1;
    }

    if (!*book && ind != 1) {
        errno = EINVAL;
        return -1;
    }

    struct AddressNode *new_node = malloc(sizeof(*new_node));
    if (!new_node) {
        errno = ENOMEM;
        return -1;
    }
    new_node->contact = *contact;
    new_node->next = NULL;

    if (!*book && ind == 1)
    {
        *book = new_node;
        return 0;
    }

    if (ind == 1) {
        new_node->next = *book;
        *book = new_node;
        return 0;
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
            return 0;
        }

        prev = head;
        head = head->next;
    }

    if (i + 1 == ind) {
        new_node->next = NULL;
        prev->next = new_node;
        return 0;
    } else {
        free(new_node);
        errno = ERANGE;
        return -1;
    }
}

int list_remove(struct AddressNode **book, const int ind)
{
    if (!book || !*book) {
        errno = EINVAL;
        return -1;
    }

    if (ind < 1) {
        errno = ERANGE;
        return -1;
    }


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
        errno = ERANGE;
        return -1;
    }
    return 0;
}

int list_get_by_index(const struct AddressNode *book, const int ind, struct Contact *contact)
{
    if (!book || !contact) {
        errno = EINVAL;
        return -1;
    }

    if (ind < 1) {
        errno = ERANGE;
        return -1;
    }

    const struct AddressNode *head = book;
    int i;
    for (i = 1; i < ind; i++)
    {
        if (head->next) {
            head = head->next;
        }else{
            errno = ERANGE;
            return -1;
        }
    }

    *contact = head->contact;
    return 0;
}

int list_size(const struct AddressNode *book)
{
    int n = 0;
    for (const struct AddressNode *head = book; head; head = head->next)
        n++;
    return n;
}

void list_free(struct AddressNode **book)
{
    if (!book)
        return;

    struct AddressNode *head = *book;
    while (head) {
        struct AddressNode *next = head->next;
        free(head);
        head = next;
    }
    *book = NULL;
}
