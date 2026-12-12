#include "inverted_search.h"

// Color macros for terminal output
#define COLOR_RESET   "\033[0m"
#define COLOR_GREEN   "\033[1;32m"   // Bright green for found confirmation and counts
#define COLOR_AQUA    "\033[1;36m"   // Aqua blue for word and file names
#define COLOR_ERROR   "\033[1;31m"   // Bright red for not-found messages

// Function to search for a specific word in a given hash table bucket
int search(Wlist *head, char *word)
{
    // If the bucket list is empty, the word does not exist in the database
    if (head == NULL)
    {
        printf(COLOR_ERROR "Search word '%s' is not found in the database\n" COLOR_RESET, word);
        return FAILURE;
    }

    // Traverse through all word nodes in the current bucket
    while (head != NULL)
    {
        // Compare the current node's word with the target word
        if (!strcmp(head->word, word))
        {
            // Print found header in green with word highlighted in aqua blue
            printf(COLOR_GREEN "Word '" COLOR_AQUA "%s" COLOR_GREEN "' is present in %d file(s):\n" COLOR_RESET,
                   word, head->file_count);

            // Traverse the link table to print each filename and word frequency
            Ltable *Thead = head->Tlink;
            while (Thead != NULL)
            {
                printf("  In file : " COLOR_AQUA "%-15s" COLOR_RESET " -> " COLOR_GREEN "%d time(s)\n" COLOR_RESET,
                       Thead->file_name, Thead->word_count);
                Thead = Thead->table_link; // Move to the next file node
            }
            return SUCCESS;
        }
        head = head->link; // Move to the next word node in the bucket
    }

    // Word was not found after checking the entire bucket
    printf(COLOR_ERROR "Search word '%s' is not found in the database\n" COLOR_RESET, word);
    return FAILURE;
}