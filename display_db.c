#include "inverted_search.h"

// High-intensity ANSI color macros for dark terminals
#define TBL_RESET   "\033[0m"
#define TBL_AQUA    "\033[1;96m"   // Extra-bright Aqua Cyan for database values
#define TBL_HEADER  "\033[1;94m"   // Electric Sky Blue for title and column headers
#define TBL_BORDER  "\033[0;90m"   // Muted Slate Gray for clean, subtle table borders
#define TBL_ERROR   "\033[1;91m"   // Bright Red for empty/error messages

// Function to display the entire inverted search database in a formatted table
void display_database(Wlist *head[])
{
    int empty = 1; // Flag to check if the database has any words

    // Print the centered title and top double border
    printf("\n" TBL_HEADER "                    INVERTED SEARCH DATABASE\n" TBL_RESET);
    printf(TBL_BORDER "========================================================================\n" TBL_RESET);
    printf(TBL_BORDER "|" TBL_HEADER " Word            " TBL_BORDER "|" TBL_HEADER " File Count " TBL_BORDER "|" TBL_HEADER " File Name           " TBL_BORDER "|" TBL_HEADER " Word Count " TBL_BORDER "|\n" TBL_RESET);
    printf(TBL_BORDER "========================================================================\n" TBL_RESET);

    // Loop through all 27 hash table buckets (0-25 for a-z, 26 for special characters)
    for (int i = 0; i < 27; i++)
    {
        // If the bucket is not empty, print all word entries in that bucket
        if (head[i] != NULL)
        {
            empty = 0; // Mark database as non-empty
            print_word_count(head[i]); // Print word nodes and their linked file nodes
        }
    }

    // If no words exist in any bucket, print a message inside the table
    if (empty)
    {
        printf(TBL_BORDER "|" TBL_ERROR "                         DATABASE IS EMPTY!                           " TBL_BORDER "|\n" TBL_RESET);
        printf(TBL_BORDER "========================================================================\n" TBL_RESET);
    }
}

// Function to print each word node and its corresponding file table nodes
int print_word_count(Wlist *head)
{
    // Traverse through every word node in the current bucket
    while (head != NULL)
    {
        // Pointer to the first file node in the link table
        Ltable *Thead = head->Tlink;

        // Safety check in case Tlink is NULL
        if (Thead != NULL)
        {
            // Print the first row for this word (Word, File Count, first File Name, Word Count)
            printf(TBL_BORDER "| " TBL_AQUA "%-15s " TBL_BORDER "| " TBL_AQUA "%-10d " TBL_BORDER "| " TBL_AQUA "%-19s " TBL_BORDER "| " TBL_AQUA "%-10d " TBL_BORDER "|\n" TBL_RESET,
                   head->word, head->file_count, Thead->file_name, Thead->word_count);

            // Move to the next file node if the word appears in multiple files
            Thead = Thead->table_link;
            while (Thead != NULL)
            {
                // Print additional files for the same word on aligned sub-rows
                printf(TBL_BORDER "|                 |            | " TBL_AQUA "%-19s " TBL_BORDER "| " TBL_AQUA "%-10d " TBL_BORDER "|\n" TBL_RESET,
                       Thead->file_name, Thead->word_count);
                Thead = Thead->table_link; // Advance to the next file node
            }
        }

        // Print a dashed separator line after each word entry
        printf(TBL_BORDER "------------------------------------------------------------------------\n" TBL_RESET);

        head = head->link; // Move to the next word node in the bucket
    }
    return SUCCESS;
}