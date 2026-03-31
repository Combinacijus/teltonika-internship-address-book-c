#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct Contact {
    char name[32];
    char surname[32];
    char email[64];
    char number[16];
};

struct AddressBook {
    struct Contact contact;
    struct AddressBook *next;
};

struct Contact create_contact(char name[], char surname[], char email[], char number[]);
void print_contact(struct Contact contact);
void add_contact(struct AddressBook **book, struct Contact contact);
void load_address_book(struct AddressBook **book, char filename[]);
void print_address_book(const struct AddressBook *book);
void delete_address_book(struct AddressBook **book);

int main(void)
{
    struct AddressBook *book = NULL;
    struct Contact contact = create_contact("MyName", "Surname", "this.is.an.email@gmail.com", "+370894587765");
    add_contact(&book, contact);
    contact = create_contact("MyName2", "Surname2", "this.is.an.email2@gmail.com", "+370894587765");
    add_contact(&book, contact);
    load_address_book(&book, "../address_book.csv");
    print_address_book(book);
    delete_address_book(&book);

    return 0;
}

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
    printf("Name: %s\n", contact.name);
    printf("Surname: %s\n", contact.surname);
    printf("Email: %s\n", contact.email);
    printf("Number: %s\n", contact.number);
}

void add_contact(struct AddressBook **book, struct Contact contact)
{
    struct AddressBook *new_node = malloc(sizeof(struct AddressBook));
    if (new_node == NULL){
        perror("Address book");
        return;
    }
    new_node->contact = contact;
    new_node->next = NULL;

    if (*book == NULL){
        *book = new_node;
        return;
    }

    struct AddressBook *head = *book;
    while (head->next != NULL){
        head = head->next;
    }
    head->next = new_node;
}

void load_address_book(struct AddressBook **book, char filename[])
{
    printf("\n ---- Load Address Book ----\n");

    FILE *fp = fopen(filename, "r");
    if (fp == NULL){
        perror(filename);
        return;
    }

    char buf[256] = {0};
    int i = 0;
    while (fgets(buf, sizeof(buf) - 1, fp)) {
        i++;

        if (strchr(buf, '\n') == 0 && !feof(fp)){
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

        if (number){
            number[strcspn(number, "\n")] = 0;
        }

        if (!name || !surname || !email || !number){
            fprintf(stderr, "Malformed csv line #%d\n", i);
            continue;
        }

        struct Contact c = create_contact(name, surname, email, number);
        add_contact(book, c);

        if (feof(fp)){
            break;
        }
    }
        
    fclose(fp);
}

void print_address_book(const struct AddressBook *book){
    printf("\n ---- Address Book ----\n");
    int i = 0;
    const struct AddressBook *head = book;
    while (head != NULL){
        i++;
        struct Contact c = head->contact;
        // Lithaunian letters are 2 bytes which makes padding wrong
        printf("%3d. %20s %25s %40s %20s\n", i, c.name, c.surname, c.email, c.number);
        head = head->next;
    }

    if (i == 0){
        printf("~ Address book is empty ~\n");
    }
}

void delete_address_book(struct AddressBook **book)
{
    struct AddressBook *head = *book;
    while (head != NULL){
        struct AddressBook *next = head->next;
        free(head);
        head = next;
    }

    *book = NULL;
}