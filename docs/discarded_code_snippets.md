```C
// No special root node case but complex pointers
void add_contact(struct AddressBook **book, struct Contact *contact)
{
    struct AddressBook *new_node = malloc(sizeof(struct AddressBook));
    if (new_node == NULL){
        perror("Address book");
        return;
    }
    new_node->node = contact;
    new_node->next = NULL;

    struct AddressBook **head = book;
    while (*head != NULL){
        head = &(*head)->next;
    }
    *head = new_node;
}
```