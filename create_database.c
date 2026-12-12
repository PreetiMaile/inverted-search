#include "inverted_search.h"

char *file_name; // Global pointer used by update_link_table() to record the current filename

// Function to iterate through the validated file linked list and populate the database
void create_database(Flist *f_head, Wlist *head[])
{
    // Traverse through every file in the linked list
    while (f_head != NULL)
    {
        // Read words from the current file and insert/update them in the hash table
        read_datafile(f_head, head, f_head->file_name);
        f_head = f_head->link; // Move to the next file node
    }
    printf(COLOR_SUCCESS "Database creation successful!\n" COLOR_RESET);
}

int hash_function(const char *word)
{
    if (word == NULL || word[0] == '\0')
        return 26;
    int ch = tolower((unsigned char)word[0]);
    if (ch >= 'a' && ch <= 'z')
        return ch - 'a';
    return 26;
}

// Function to read words from a single file and build/update the Wlist hash table
Wlist *read_datafile(Flist *file, Wlist *head[], char *filename)
{
    (void)file;
    // Open the target file in read mode
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        printf(COLOR_ERROR "Error: Unable to open %s\n" COLOR_RESET, filename);
        return NULL;
    }

    file_name = filename; // Set global filename for insert_at_last() -> update_link_table()
    char word[WORD_SIZE];

    // Read each space-separated word until End-Of-File
    while (fscanf(fptr, "%63s", word) == 1)
    {
        int flag = 1; // Flag to track whether the word needs to be inserted as a new Wlist node

        // Calculate hash index (0-25 for alphabets a-z, 26 for special characters/digits)
        int index = hash_function(word);

        // If the bucket is not empty, check if the word already exists
        if (head[index] != NULL)
        {
            Wlist *temp = head[index];
            while (temp != NULL)
            {
                if (!strcmp(temp->word, word))
                {
                    // Word already exists -> update word/file counts in its link table
                    update_word_count(&temp, filename);
                    flag = 0; // No need to insert a new Wlist node
                    break;
                }
                temp = temp->link; // Move to the next word node in the bucket
            }
        }

        // If the word was not found in the bucket, insert it at the end of Wlist
        if (flag)
        {
            insert_at_last(&head[index], word);
        }
    }

    fclose(fptr); // Close the file after reading all words
    return NULL;
}

// Function to increment word_count for an existing file or add a new Ltable node for a new file
int update_word_count(Wlist **head, char *file_name)
{
    Ltable *temp = (*head)->Tlink;
    Ltable *prev = NULL;

    // Traverse the link table to check if this file is already recorded for this word
    while (temp != NULL)
    {
        if (!strcmp(temp->file_name, file_name))
        {
            temp->word_count++; // Same file -> increment the word occurrence count
            return SUCCESS;
        }
        prev = temp;
        temp = temp->table_link; // Move to the next file node
    }

    // Different file -> create a new Ltable node and increment the word's file_count
    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL)
        return FAILURE;

    new->word_count = 1;
    snprintf(new->file_name, FNAME_SIZE, "%s", file_name);
    new->table_link = NULL;

    // Link the new Ltable node at the end of the word's Tlink list
    if (prev == NULL)
        (*head)->Tlink = new;
    else
        prev->table_link = new;

    (*head)->file_count++; // Increment total number of files containing this word
    return SUCCESS;
}