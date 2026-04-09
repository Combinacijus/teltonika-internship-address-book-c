#include "address_list.h"
#include <errno.h>
#include <stdlib.h>

struct AddressNode {
    struct Contact contact;
    struct AddressNode *next;
};

struct AddressList {
    struct AddressNode *head;
    size_t size;
};

struct AddressList* address_list_create(void)
{
    struct AddressList *book = malloc(sizeof(*book));
    if (!book) {
        errno = ENOMEM;
        return NULL;
    }

    book->head = NULL;
    book->size = 0;
    return book;
}

void address_list_destroy(struct AddressList **book)
{
    address_list_clear(*book);
    free(*book);
    *book = NULL;
}

void address_list_clear(struct AddressList *book)
{
    if (!book)
        return;

    struct AddressNode *cur = book->head;
    while (cur) {
        struct AddressNode *next = cur->next;
        free(cur);
        cur = next;
    }

    book->head = NULL;
    book->size = 0;
}

int address_list_add(struct AddressList *book, const struct Contact *contact)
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

    if (!book->head) {
        book->head = new_node;
    } else {
        struct AddressNode *cur = book->head;
        while (cur->next)
            cur = cur->next;
        cur->next = new_node;
    }

    book->size++;
    return 0;
}

int address_list_insert(struct AddressList *book, const size_t ind, const struct Contact *contact)
{
    if (!book || !contact) {
        errno = EINVAL;
        return -1;
    }

    if (ind < 1 || ind > book->size + 1) {
        errno = ERANGE;
        return -1;
    }

    struct AddressNode *new_node = malloc(sizeof(*new_node));
    if (!new_node) {
        errno = ENOMEM;
        return -1;
    }
    new_node->contact = *contact;
    new_node->next = NULL;

    if (ind == 1) {
        new_node->next = book->head;
        book->head = new_node;
    } else {
        struct AddressNode *cur = book->head;
        for (size_t i = 1; i < ind - 1; i++)
            cur = cur->next;

        new_node->next = cur->next;
        cur->next = new_node;
    }

    book->size++;
    return 0;
}

int address_list_remove(struct AddressList *book, const size_t ind)
{
    if (!book) {
        errno = EINVAL;
        return -1;
    }

    if (ind < 1 || ind > book->size) {
        errno = ERANGE;
        return -1;
    }

    struct AddressNode *to_delete;

    if (ind == 1) {
        to_delete = book->head;
        book->head = to_delete->next;
    } else {
        struct AddressNode *prev = book->head;
        for (size_t i = 1; i < ind - 1; i++)
            prev = prev->next;

        to_delete = prev->next;
        prev->next = to_delete->next;
    }
    
    free(to_delete);
    book->size--;
    return 0;
}

int address_list_get_by_index(const struct AddressList *book, const size_t ind, struct Contact *contact)
{
    if (!book || !contact) {
        errno = EINVAL;
        return -1;
    }

    if (ind < 1 || ind > book->size) {
        errno = ERANGE;
        return -1;
    }

    const struct AddressNode *cur = book->head;
    for (size_t i = 1; i < ind; i++)
        cur = cur->next;

    *contact = cur->contact;
    return 0;
}

size_t address_list_size(const struct AddressList *book)
{
    return book ? book->size : 0;
}
