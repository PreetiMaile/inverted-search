/*
===============================================================================
                    Project 3: Inverted Search
===============================================================================

Title       : Inverted Search

Description :
    Inverted Search is a console-based C application that builds a searchable
    index (database) from a collection of text files. For every unique word,
    the database records which files contain that word and how many times it
    appears in each file. This is the same idea used by search engines to
    look up documents from keywords quickly. The database is stored in memory
    as a hash table of 27 buckets, where each bucket holds a linked list of
    word nodes and each word node holds a linked list of file nodes. The
    program takes the input file names as command-line arguments and provides
    a menu-driven interface to create, display, update, search and save the
    database.

Features :
    1. File Validation
       - Accepts only files with a ".txt" extension.
       - Rejects files that do not exist, cannot be opened, or are empty.
       - Detects duplicate file names and stores only valid, unique files in
         a doubly linked list.

    2. Create Database
       - Reads every word from each validated file and stores it in the hash
         table.
       - Maintains, for each word, the number of files it appears in and the
         count of its occurrences in each file.
       - Skips files that were already loaded from a saved database.

    3. Hash Table Indexing
       - Uses 27 buckets: indexes 0-25 for words starting with a letter
         (A/a to Z/z) and index 26 for words starting with any other
         character.
       - Handles collisions by chaining word nodes in a linked list.

    4. Display Database
       - Prints the complete database in the format
         # index : word : file_count : file_name : word_count ... #
       - Reports when the database is empty.

    5. Search
       - Searches for a word in its hash bucket and displays the number of
         files it appears in, along with the file names and word counts.
       - Reports "DATA NOT FOUND" if the word is absent.

    6. Update Database
       - Restores the database from a previously saved .txt backup file.
       - Validates the backup file name and content before loading.
       - Merges the restored file names and word counts into the existing
         database without duplicating entries.

    7. Save Database
       - Writes the database to a user-specified .txt file.
       - If the file already holds a valid database, asks the user to
         append, overwrite or exit.

    8. Dynamic Memory Management
       - File names, word nodes and file nodes are allocated dynamically
         using linked lists.
       - Checks for allocation failures and reports them.

    9. Colored Console Output
       - Uses ANSI escape codes through the SET_COLOR macro to show errors,
         warnings, success messages and results in different colors.

Data Structures :
    - dlist   : Doubly linked list of valid input file names.
    - hash_t  : Hash table entry (index and pointer to the word list).
    - main_n  : Main node holding a word, its file count, and its file list.
    - sub_n   : Sub node holding a file name and the word count in that file.

Usage :
    ./inverted_search <file1.txt> <file2.txt> ...
    Example : ./inverted_search file1.txt file2.txt file3.txt

Menu :
    1. Create DATABASE
    2. Display DATABASE
    3. Update DATABASE
    4. Search
    5. Save DATABASE
    6. EXIT

Files :
    - structs.h  : Structure definitions (dlist, hash_t, main_n, sub_n).
    - basic.h    : Macros, color codes, and function declarations.
    - basic.c    : Linked list utilities, hash index calculation, word lookup.
    - file.c     : File validation and word extraction from files.
    - hash.c     : Hash table initialization, node insertion and update,
                   and storing data to a file.
    - database.c : Create, update, display, search and save database operations.
    - main.c     : Program entry point, menu handling and main loop.

Author : Preeti Maile

Batch : 26019
===============================================================================
*/

#include "inverted_search.h"

int main(int argc, char *argv[])
{
#ifdef _WIN32
    system("cls"); // Clear the terminal screen for a clean startup
#else
    system("clear"); // Clear the terminal screen for a clean startup
#endif

    // Validate command-line arguments (at least one file must be passed)
    if (argc <= 1)
    {
        printf(COLOR_ERROR "Enter the valid number of arguments\n" COLOR_RESET);
        printf(COLOR_PINK "USAGE : ./inverted_search file1.txt file2.txt .......\n" COLOR_RESET);
        return FAILURE;
    }

    // Declare head pointer for the validated file linked list
    Flist *f_head = NULL;

    // Declare and initialize the 27-bucket hash table (0-25 for a-z, 26 for special characters)
    Wlist *head[27] = {NULL};

    // Validate command-line files (existence, non-empty content, no duplicates)
    file_validation_n_file_list(&f_head, argv);

    // Terminate if no valid files were added to the linked list
    if (f_head == NULL)
    {
        printf(COLOR_ERROR "No files added to file linked list\n" COLOR_RESET);
        printf(COLOR_ERROR "Hence the process will be terminated\n" COLOR_RESET);
        return FAILURE;
    }

    int choice;
    int db_created = 0; // Flag to prevent creating the initial database multiple times

    // Interactive menu loop
    do
    {
        printf(COLOR_PINK "\nInverted Search Menu:\n" COLOR_RESET);
        printf(COLOR_PINK "1. Create Database\n" COLOR_RESET);
        printf(COLOR_PINK "2. Display Database\n" COLOR_RESET);
        printf(COLOR_PINK "3. Search Database\n" COLOR_RESET);
        printf(COLOR_PINK "4. Update Database\n" COLOR_RESET);
        printf(COLOR_PINK "5. Save Database\n" COLOR_RESET);
        printf(COLOR_PINK "6. Exit\n" COLOR_RESET);
        printf(COLOR_PINK "Enter your choice : " COLOR_RESET);

        // Read user menu choice and clear buffer if non-numeric input is entered
        if (scanf("%d", &choice) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            choice = 0;
        }

        switch (choice)
        {
            case 1:
                // Create database only once from the initial validated file list
                if (db_created == 0)
                {
                    create_database(f_head, head);
                    db_created = 1;
                }
                else
                {
                    printf(COLOR_ERROR "Database is already created!\n" COLOR_RESET);
                }
                break;

            case 2:
                // Display all indexed words and file counts in table format
                display_database(head);
                break;

            case 3:
            {
                // Prompt for a word, compute its hash bucket index, and search
                char word[WORD_SIZE];
                printf(COLOR_PINK "Enter the word to search: " COLOR_RESET);
                if (scanf("%63s", word) != 1)
                {
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }

                int index = hash_function(word);
                search(head[index], word);
                break;
            }

            case 4:
                // Update database from a backup file or a new raw text file
                update_database(head, &f_head);
                break;

            case 5:
                // Save current database state into a .txt backup file
                save_database(head);
                break;

            case 6:
                printf(COLOR_SUCCESS "Exiting...\n" COLOR_RESET);
                break;

            default:
                printf(COLOR_ERROR "Invalid option\n" COLOR_RESET);
        }
    } while (choice != 6);

    return SUCCESS;
}