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

int address_book_get_by_index(const struct AddressNode *book, const int ind, struct Contact *contact)
{
    return list_get_by_index(book, ind, contact);
}


int address_book_get_by(const struct AddressNode *book,
                        const char *search_str,
                        enum SearchField search_field,
                        struct AddressNode **book_match)
{
    if (!search_str || !book_match) {
        errno = EINVAL;
        return -1;
    }

    int count = list_size(book);
    int found = 0;

    for (int i = 1; i <= count; i++) {
        struct Contact c;

        if (list_get_by_index(book, i, &c) < 0)
            continue;

        const char *field_str = NULL;
        switch (search_field) {
            case SEARCH_BY_NAME:
                field_str = c.name;
                break;
            case SEARCH_BY_SURNAME:
                field_str = c.surname;
                break;
            case SEARCH_BY_EMAIL:
                field_str = c.email;
                break;
            case SEARCH_BY_NUMBER:
                field_str = c.number;
                break;
            default:
                errno = EINVAL;
                return -1;
        }

        if (field_str && strstr(field_str, search_str)) {
            if (list_add(book_match, &c) < 0)
                return -1;   /* errno propagated */
            found = 1;
        }
    }

    if (!found) {
        errno = ENOENT;
        return -1;
    }
    return 0;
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

        struct Contact c;
        if (create_contact(&c, name, surname, email, number) < 0) {
            fclose(fp);
            return -1;
        }

        if (address_book_add(book, &c) < 0) {
            fclose(fp);
            return -1;
        }

        if (feof(fp))
            break;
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

    int n = list_size(book);
    for (int i = 1; i <= n; i++) {
        struct Contact c;

        if (address_book_get_by_index(book, i, &c) < 0) {
            fclose(fp);
            return -1;
        }

        fprintf(fp, "%s,%s,%s,%s\n", c.name, c.surname, c.email, c.number);
    }

    printf("Address Book Saved %s\n", filepath);
    fclose(fp);
    return 0;
}

void address_book_free(struct AddressNode **book)
{
    list_free(book);
}
