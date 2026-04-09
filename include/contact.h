#ifndef CONTACT_H
#define CONTACT_H

struct Contact {
    char name[32];
    char surname[32];
    char email[64];
    char number[16];
};

int is_contact_valid(const struct Contact *contact);
int create_contact(struct Contact *contact, const char *name, const char *surname, const char *email, const char *number);

#endif // CONTACT_H
