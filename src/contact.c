#include "contact.h"
#include <string.h>

int is_contact_valid(const struct Contact *contact)
{
    if (!contact)
        return 0;

    if (contact->name[0] == '\0' ||
        contact->surname[0] == '\0' ||
        contact->email[0] == '\0' ||
        contact->number[0] == '\0') {
        return 0;
    }

    // if (!strchr(contact->email, '@'))
    //         return 0;

    // for (const char *p = contact->number; *p; ++p) {
    // if (!isdigit((unsigned char)*p) &&
    //     *p != '+' &&
    //     *p != ' ')
    //     return 0;
    // }

    return 1;
}

struct Contact create_contact(const char *name, const char *surname, const char *email, const char *number)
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