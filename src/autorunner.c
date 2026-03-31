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
    struct Contact *node;
    struct AddressBook *next;
};

struct Contact* create_contact(char name[], char surname[], char email[], char number[]);
void print_contact(struct Contact *contact);
void add_contact(struct AddressBook **book, struct Contact *contact);
void print_address_book(const struct AddressBook *book);

int main(void)
{
    struct AddressBook *book = {0};
    struct Contact *contact = create_contact("MyName", "Surname", "this.is.an.email@gmail.com", "+370894587765");

    print_contact(contact);
    // add_contact(&book, contact);
    // add_contact(&book, contact);
    // add_contact(&book, contact);
    
    // struct Contact *contact2 = create_contact("MyName2", "Surname2", "this.is.an.email2@gmail.com", "+370894587765");
    // add_contact(&book, contact2);
    // add_contact(&book, contact2);

    print_address_book(book);

    return 0;
}

struct Contact* create_contact(char name[], char surname[], char email[], char number[])
{
    struct Contact *contact = malloc(sizeof(struct Contact));
    if (contact != NULL){
        strncpy(contact->name, name, sizeof(contact->name) - 1);
        strncpy(contact->surname, surname, sizeof(contact->surname) - 1);
        strncpy(contact->email, email, sizeof(contact->email) - 1);
        strncpy(contact->number, number, sizeof(contact->number) - 1);
        contact->name[sizeof(contact->name)-1] = '\0';
        contact->surname[sizeof(contact->surname)-1] = '\0';
        contact->email[sizeof(contact->email)-1] = '\0';
        contact->number[sizeof(contact->number)-1] = '\0';
    } else {
        perror("Contact");
    }

    return contact;
}

void print_contact(struct Contact *contact)
{
    printf("Name: %s\n", contact->name);
    printf("Surname: %s\n", contact->surname);
    printf("Email: %s\n", contact->email);
    printf("Number: %s\n", contact->number);
}

void add_contact(struct AddressBook **book, struct Contact *contact)
{
    struct AddressBook *new_node = malloc(sizeof(struct AddressBook));
    if (new_node == NULL){
        perror("Address book");
        return;
    }
    new_node->node = contact;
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

void print_address_book(const struct AddressBook *book){
    printf("\n ---- Address Book ----\n");
    int i = 0;
    const struct AddressBook *head = book;
    while (head != NULL){
        i++;
        struct Contact *n = head->node;
        printf("%d. %s %s %s %s\n", i, n->name, n->surname, n->email, n->number);
        head = head->next;
    }

    if (i == 0){
        printf("Address book is empty\n");
    }
}
