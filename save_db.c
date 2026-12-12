#include "inverted_search.h"

// Function to validate the backup filename and save the entire hash table to a file
int save_database(Wlist *head[])
{
    char file_name[FNAME_SIZE];
    printf(COLOR_PINK "Enter the filename to save database (e.g., backup.txt): " COLOR_RESET);
    if (scanf("%63s", file_name) != 1)
        return FAILURE;

    // Check if the entered filename ends with a valid ".txt" extension
    char *ext = strrchr(file_name, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf(COLOR_ERROR "Invalid file name! Please enter a .txt file.\n" COLOR_RESET);
        return FAILURE;
    }

    // Open the target file in write mode
    FILE *fptr = fopen(file_name, "w");
    if (fptr == NULL)
    {
        printf(COLOR_ERROR "Unable to open %s for writing\n" COLOR_RESET, file_name);
        return FAILURE;
    }

    // Iterate through all 27 hash buckets and write non-empty lists to the file
    for (int i = 0; i < 27; i++)
    {
        if (head[i] != NULL)
        {
            write_databasefile(head[i], fptr);
        }
    }

    fclose(fptr); // Close the file after writing all records
    printf(COLOR_SUCCESS "Database saved successfully to " COLOR_AQUA "%s\n" COLOR_RESET, file_name);
    return SUCCESS;
}

// Helper function to write all word nodes and file counts of a bucket into the backup file
void write_databasefile(Wlist *head, FILE *datafile)
{
    // Traverse each word node in the current bucket
    while (head != NULL)
    {
        // Determine the bucket index (0-25 for alphabets, 26 for special characters)
        int index = hash_function(head->word);

        // Write plain text (no ANSI colors) in format: #index:word:file_count:
        fprintf(datafile, "#%d:%s:%d:", index, head->word, head->file_count);

        // Traverse the link table and write each file_name:word_count: pair
        Ltable *Thead = head->Tlink;
        while (Thead != NULL)
        {
            fprintf(datafile, "%s:%d:", Thead->file_name, Thead->word_count);
            Thead = Thead->table_link; // Move to the next file node
        }

        // End the word entry line with '#'
        fprintf(datafile, "#\n");

        head = head->link; // Move to the next word node
    }
}