
#include "main.h"
#include <ctype.h>

// Read the words from the file
static int read_datafile(FILE *fptr, char *filename,
                         mainnode_t *hash_table[])
{
    char word[WORD_SIZE];
    int i = 0;
    int ch;

    // Read the file character by character
    while((ch = fgetc(fptr)) != EOF)
    {
        if(isalpha((unsigned char)ch))
        {
            // Store the character in the word
            if(i < WORD_SIZE - 1)
            {
                word[i] = tolower((unsigned char)ch);
                i++;
            }
        }
        else
        {
            // Check whether a word is collected
            if(i > 0)
            {
                word[i] = '\0';

                // Insert the word into the hash table
                if(insert_word(word, filename, hash_table) != SUCCESS)
                {
                    return FAILURE;
                }

                i = 0;
            }
        }
    }

    // Insert the last word if the file ends without a delimiter
    if(i > 0)
    {
        word[i] = '\0';

        if(insert_word(word, filename, hash_table) != SUCCESS)
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}

// Create the database
int create_db(filenames_t *head, mainnode_t *hash_table[])
{
    // Traverse the filename linked list
    filenames_t *file_name = head;

    while(file_name)
    {
        // Open the file in read mode
        FILE *fptr = fopen(file_name->filename, "r");

        if(fptr == NULL)
        {
            printf("Unable to open %s\n", file_name->filename);
            return FAILURE;
        }

        // Read the words from the file
        if(read_datafile(fptr, file_name->filename, hash_table) != SUCCESS)
        {
            fclose(fptr);
            return FAILURE;
        }

        // Close the file
        fclose(fptr);

        // Move to the next filename
        file_name = file_name->link;
    }

    return SUCCESS;
}
