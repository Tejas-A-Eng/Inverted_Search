
#include "main.h"

// Find the hash index for the word
static int get_index(char *word)
{
    int index;

    // Check whether the first character is an alphabet
    if(isalpha((unsigned char)word[0]))
    {
        index = tolower((unsigned char)word[0]) - 'a';
    }
    else
    {
        index = 26;
    }

    return index;
}

// Search the database
void search_db(mainnode_t *hash_table[])
{
    char word[WORD_SIZE];

    // Read the word from the user
    printf("Enter the word to search: ");
    scanf("%19s", word);

    // Convert the word into lowercase
    for(int i = 0; word[i] != '\0'; i++)
    {
        word[i] = tolower((unsigned char)word[i]);
    }

    // Find the hash index
    int index = get_index(word);

    // Check whether the hash index is empty
    if(hash_table[index] == NULL)
    {
        printf("Word not found\n");
        return;
    }

    // Traverse the main node list
    mainnode_t *temp = hash_table[index];

    while(temp != NULL)
    {
        // Check whether the word matches
        if(strcmp(temp->word, word) == 0)
        {
            printf("Word found: %s\n", temp->word);
            printf("File count: %d\n", temp->file_count);

            // Traverse the sub node list
            subnode_t *sub_temp = temp->link;

            while(sub_temp != NULL)
            {
                printf("%s : %d time(s)\n",
                       sub_temp->f_name,
                       sub_temp->word_count);

                sub_temp = sub_temp->link;
            }

            return;
        }

        temp = temp->next;
    }

    printf("Word not found\n");
}
