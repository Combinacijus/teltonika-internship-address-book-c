#include "address_book.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static const char *CSV_DELIM = ",";

void address_book_add(struct AddressNode **book, const struct Contact *contact)
{
    if (!is_contact_valid(contact)) {
        fprintf(stderr, "Invalid contact address_book_add()\n");
        return;
    }

    list_add(book, contact);
}

void address_book_insert(struct AddressNode **book, const int ind, const struct Contact *contact)
{
    if (!is_contact_valid(contact)) {
        fprintf(stderr, "Invalid contact address_book_insert()\n");
        return;
    }

    list_insert(book, ind, contact);
}

void address_book_remove(struct AddressNode **book, const int ind)
{
    list_remove(book, ind);
}

int address_book_get_by_index(struct AddressNode *book, const int ind, struct Contact *contact)
{
    return list_get_by_index(book, ind, contact);
}

int address_book_get_by(const struct AddressNode *book, const char *search_str, enum SearchField search_field, struct Contact *contact)
{
    return list_get_by(book, search_str, search_field, contact);
}

void address_book_load(struct AddressNode **book, const char *filename)
{
    char filepath[PATH_MAX];
    if (filename[0] == '/' || !getenv("HOME")){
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
        list_add(book, &c);

        if (feof(fp)) {
            break;
        }
    }

    printf("Address Book Loaded %s\n", filepath);
        
    fclose(fp);
}

void address_book_save(const struct AddressNode *book, const char *filename)
{
    char filepath[PATH_MAX];
    if (filename[0] == '/' || !getenv("HOME")){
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

    printf("Address Book Saved %s\n", filepath);

    fclose(fp);
}

void address_book_free(struct AddressNode **book)
{
    list_free(book);
}
