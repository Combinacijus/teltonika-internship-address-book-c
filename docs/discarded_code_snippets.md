```C
// No special root node case but complex pointers
void add_contact(struct AddressBook **book, struct Contact *contact)
{
    struct AddressBook *new_node = malloc(sizeof(struct AddressBook));
    if (!new_node){
        perror("Address book");
        return;
    }
    new_node->node = contact;
    new_node->next = NULL;

    struct AddressBook **head = book;
    while (*head){
        head = &(*head)->next;
    }
    *head = new_node;
}
```