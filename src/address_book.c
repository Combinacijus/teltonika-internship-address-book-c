#include "address_book.h"
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static const char *CSV_DELIM = ",";

const char *search_field_str[SEARCH_FIELD_COUNT] = {
    "Index",
    "Name",
    "Surname",
    "Email",
    "Number"
};

int address_book_add(struct AddressNode **book, const struct Contact *contact)
{
    if (!is_contact_valid(contact)) {
        errno = EINVAL;
        return -1;
    }
    return list_add(book, contact);
}

int address_book_insert(struct AddressNode **book, int ind,
                        const struct Contact *contact)
{
    if (!is_contact_valid(contact)) {
        errno = EINVAL;
        return -1;
    }

    return list_insert(book, ind, contact);
}

int address_book_remove(struct AddressNode **book, const int ind)
{
    return list_remove(book, ind);
}

int address_book_get_by_index(struct AddressNode *book, const int ind, struct Contact *contact)
{
    return list_get_by_index(book, ind, contact);
}

int address_book_get_by(const struct AddressNode *book, const char *search_str, enum SearchField search_field, struct AddressNode **book_match)
{
    int found = 0;

    if (!book) {
        errno = ERANGE;
        return -1;
    }

    if (!search_str || strlen(search_str) == 0) {
        errno = EINVAL;
        return -1;
    }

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
                errno = EINVAL;
                return -1;
        }

        if (str && strstr(str, search_str))
        {
            list_add(book_match, &head->contact);
            found = 1;
        }
        head = head->next;
    }

    if (found) {
        return 0;
    } else {
        errno = ENOENT;
        return -1;
    }
}

int address_book_load(struct AddressNode **book, const char *filename)
{
    if (!book || !filename) {
        errno = EINVAL;
        return -1;
    }

    char filepath[PATH_MAX];
    if (filename[0] == '/' || !getenv("HOME")){
        snprintf(filepath, sizeof(filepath), "%s", filename);
    }else{
        snprintf(filepath, sizeof(filepath), "%s/%s", getenv("HOME"), filename);
    }

    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        perror(filepath);
        return -1;
    }

    char buf[256] = {0};
    int i = 0;
    while (fgets(buf, sizeof(buf), fp)) {
        i++;

        if (!strchr(buf, '\n')) {
            int ch;
            while ((ch = getc(fp)) != '\n' && ch != EOF);
            fprintf(stderr, "Failed to read csv line #%d\n", i);
            continue;
        }

        // printf("BUF: %s", buf);
        char *name = strtok(buf, CSV_DELIM);
        char *surname = strtok(NULL, CSV_DELIM);
        char *email = strtok(NULL, CSV_DELIM);
        char *number = strtok(NULL, CSV_DELIM);

        if (number) {
            number[strcspn(number, "\n")] = 0;
        }

        if (!name || !surname || !email || !number) {
            fprintf(stderr, "Malformed csv line #%d\n", i);
            continue;
        }

        struct Contact c = create_contact(name, surname, email, number);

        if (address_book_add(book, &c) < 0) {
            fclose(fp);
            return -1;
        }

        if (feof(fp)) {
            break;
        }
    }

    printf("Address Book Loaded %s\n", filepath);
    fclose(fp);
    return 0;
}

int address_book_save(const struct AddressNode *book, const char *filename)
{
    if (!filename) {
        errno = EINVAL;
        return -1;
    }

    char filepath[PATH_MAX];
    if (filename[0] == '/' || !getenv("HOME")){
        snprintf(filepath, sizeof(filepath), "%s", filename);
    }else{
        snprintf(filepath, sizeof(filepath), "%s/%s", getenv("HOME"), filename);
    }

    FILE *fp = fopen(filepath, "w");
    if (!fp) {
        perror(filepath);
        return -1;
    }

    const struct AddressNode *head = book;
    while (head) {
        const struct Contact *c = &head->contact;
        fprintf(fp, "%s,%s,%s,%s\n", c->name, c->surname, c->email, c->number);
        head = head->next;
    }

    printf("Address Book Saved %s\n", filepath);
    fclose(fp);
    return 0;
}

void address_book_free(struct AddressNode **book)
{
    list_free(book);
}
