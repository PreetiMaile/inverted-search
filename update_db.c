#include "inverted_search.h"

extern char *file_name;

// Function to update the database from either a saved backup file or a new raw text file
int update_database(Wlist *head[], Flist **f_head)
{
    char input_file[FNAME_SIZE];
    printf(COLOR_PINK "Enter the backup/new filename: " COLOR_RESET);
    if (scanf("%63s", input_file) != 1)
        return FAILURE;

    // Check if the file exists and is non-empty
    int status = isFileEmpty(input_file);
    if (status == FILE_NOTAVAILABLE)
    {
        printf(COLOR_ERROR "File %s is not available\n" COLOR_RESET, input_file);
        return FAILURE;
    }
    else if (status == FILE_EMPTY)
    {
        printf(COLOR_ERROR "File %s is empty\n" COLOR_RESET, input_file);
        return FAILURE;
    }

    // Open the file in read mode
    FILE *fptr = fopen(input_file, "r");
    if (fptr == NULL)
        return FAILURE;

    // Check if the file starts with '#' (indicates a previously saved database backup)
    if (fgetc(fptr) == '#')
    {
        rewind(fptr); // Reset file pointer back to the start of the file
        int index, fc, wc;
        char word[WORD_SIZE];
        char fname[FNAME_SIZE];

        // Read each formatted line: #index:word:file_count:
        while (fscanf(fptr, "#%d:%63[^:]:%d:", &index, word, &fc) == 3)
        {
            if (index < 0 || index > 26 || fc < 0)
                break;

            // Loop 'fc' times to read every file_name:word_count: entry for this word
            for (int i = 0; i < fc; i++)
            {
                if (fscanf(fptr, "%63[^:]:%d:", fname, &wc) != 2)
                    break;

                // Add the filename to f_head so it isn't indexed twice later
                to_create_list_of_files(f_head, fname);

                // Search the bucket to see if the word is already in the hash table
                Wlist *temp = head[index];
                Wlist *found = NULL;
                while (temp != NULL)
                {
                    if (strcmp(temp->word, word) == 0)
                    {
                        found = temp;
                        break;
                    }
                    temp = temp->link;
                }

                // Case 1: Word is not in the hash table yet -> insert new Wlist node
                if (found == NULL)
                {
                    file_name = fname;
                    if (insert_at_last(&head[index], word) == SUCCESS)
                    {
                        // Navigate to the newly added Wlist node and set its exact word count
                        Wlist *last = head[index];
                        while (last != NULL && last->link != NULL)
                            last = last->link;
                        if (last != NULL && last->Tlink != NULL)
                            last->Tlink->word_count = wc;
                    }
                }
                // Case 2: Word already exists -> check if this specific file is already linked
                else
                {
                    Ltable *lt = found->Tlink;
                    int file_exists = 0;
                    while (lt != NULL)
                    {
                        if (strcmp(lt->file_name, fname) == 0)
                        {
                            file_exists = 1;
                            break;
                        }
                        lt = lt->table_link;
                    }

                    // If the file is not linked yet, append a new Ltable node with its word count
                    if (!file_exists)
                    {
                        update_word_count(&found, fname);
                        Ltable *last_lt = found->Tlink;
                        while (last_lt->table_link != NULL)
                            last_lt = last_lt->table_link;
                        last_lt->word_count = wc;
                    }
                }
            }
            fscanf(fptr, "#\n"); // Consume the trailing '#' and newline at the end of the record
        }
        fclose(fptr);
        printf(COLOR_SUCCESS "Database restored successfully from " COLOR_AQUA "%s" COLOR_SUCCESS "!\n" COLOR_RESET, input_file);
        return SUCCESS;
    }

    // If the file does not start with '#', treat it as a new raw text file to index
    fclose(fptr);
    int list_status = to_create_list_of_files(f_head, input_file);
    if (list_status == REPEATATION)
    {
        printf(COLOR_ERROR "File %s is already present in the database!\n" COLOR_RESET, input_file);
        return REPEATATION;
    }
    else if (list_status == SUCCESS)
    {
        read_datafile(*f_head, head, input_file); // Index words from the new file
        printf(COLOR_SUCCESS "Database updated with " COLOR_AQUA "%s" COLOR_SUCCESS "!\n" COLOR_RESET, input_file);
        return SUCCESS;
    }

    return FAILURE;
}