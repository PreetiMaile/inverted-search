#include "inverted_search.h"

extern char *file_name;

// Function to create a new Wlist node, attach an Ltable node, and append to the bucket list
int insert_at_last(Wlist **head, data_t *data)
{
    // Allocate memory for a new word list node
    Wlist *new = malloc(sizeof(Wlist));
    if (new == NULL)
    {
        printf(COLOR_ERROR "Error: Memory allocation failed for word '%s'\n" COLOR_RESET, data);
        return FAILURE;
    }

    // Initialize word node fields
    new->file_count = 1;
    snprintf(new->word, WORD_SIZE, "%s", data);
    new->Tlink = NULL;
    new->link = NULL;

    // Create and link the initial file occurrence node (Ltable)
    if (update_link_table(&new) == FAILURE)
    {
        free(new);
        return FAILURE;
    }

    // If the hash bucket is empty, make the new node the head
    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    // Traverse to the last node in the bucket and link the new node at the end
    Wlist *temp = *head;
    while (temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = new;

    return SUCCESS;
}

// Function to create the first Ltable node for a newly inserted Wlist word node
int update_link_table(Wlist **head)
{
    // Allocate memory for the link table node tracking file name and word count
    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL)
        return FAILURE;

    // Initialize word count to 1 and copy the active filename
    new->word_count = 1;
    snprintf(new->file_name, FNAME_SIZE, "%s", file_name);
    new->table_link = NULL;

    // Attach the link table node to the word node
    (*head)->Tlink = new;
    return SUCCESS;
}