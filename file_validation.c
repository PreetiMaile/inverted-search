#include "inverted_search.h"

// Function to validate command-line files and add valid, unique files to the linked list
void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    int i = 1, empty;
    while (argv[i] != NULL)
    {
        // Check if the file exists and has content
        empty = isFileEmpty(argv[i]);
        if (empty == FILE_NOTAVAILABLE)
        {
            printf(COLOR_ERROR "File %s is not available\n" COLOR_RESET, argv[i]);
            printf(COLOR_ERROR "Enter a valid file\n" COLOR_RESET);
        }
        else if (empty == FILE_EMPTY)
        {
            printf(COLOR_ERROR "File %s is not having any content\n" COLOR_RESET, argv[i]);
        }
        else
        {
            // Add the valid file to the singly linked list if not already present
            int status = to_create_list_of_files(f_head, argv[i]);
            if (status == SUCCESS)
            {
                printf(COLOR_SUCCESS "Successfully inserted " COLOR_AQUA "%s" COLOR_SUCCESS " file to linked list\n" COLOR_RESET, argv[i]);
            }
            else if (status == REPEATATION)
            {
                printf(COLOR_ERROR "%s is already present\n" COLOR_RESET, argv[i]);
                printf(COLOR_ERROR "%s not added to list\n" COLOR_RESET, argv[i]);
            }
            else
            {
                printf(COLOR_ERROR "Failed to insert %s to linked list\n" COLOR_RESET, argv[i]);
            }
        }
        i++; // Move to the next command-line argument
    }
}

// Function to insert a valid file at the end of Flist while checking for duplicates
int to_create_list_of_files(Flist **f_head, char *name)
{
    Flist *temp = *f_head;
    Flist *prev = NULL;
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, name) == 0)
            return REPEATATION; // File already exists in the list

        prev = temp;
        temp = temp->link;
    }

    // Create a new node and attach it at the end of the list
    Flist *new = malloc(sizeof(Flist));
    if (new == NULL)
        return FAILURE;

    snprintf(new->file_name, FNAME_SIZE, "%s", name);
    new->link = NULL;

    if (prev == NULL)
        *f_head = new;
    else
        prev->link = new;

    return SUCCESS;
}

// Function to check if a file exists and whether it is empty
int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename, "r");

    // Check if the file failed to open (does not exist)
    if (fptr == NULL)
    {
        if (errno == ENOENT)
        {
            return FILE_NOTAVAILABLE;
        }
        return FAILURE;
    }

    // Move file pointer to the end to check the file size in bytes
    fseek(fptr, 0, SEEK_END);
    if (ftell(fptr) == 0)
    {
        fclose(fptr);
        return FILE_EMPTY; // File size is 0 bytes
    }

    fclose(fptr); // Close the file before returning
    return SUCCESS; // File exists and is non-empty
}