
#include "main.h"

// Update the database with new files
int update_db(filenames_t **head, mainnode_t *hash_table[])
{
    char filename[FNAME_SIZE];

    // Read the new filename
    printf("Enter the filename to update: ");
    scanf("%49s", filename);

    // Validate the file
    int res = validate(filename);

    if(res != SUCCESS)
    {
        if(res == NOT_FOUND)
        {
            printf("File not found\n");
        }
        else if(res == EMPTY)
        {
            printf("File is empty\n");
        }
        else
        {
            printf("Invalid file\n");
        }

        return FAILURE;
    }

    // Check whether the file is already present
    if(insert_at_last(head, filename) != SUCCESS)
    {
        printf("File already exists or insertion failed\n");
        return FAILURE;
    }

    // Find the newly inserted filename node
    filenames_t *temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    // Open the new file
    FILE *fptr = fopen(temp->filename, "r");

    if(fptr == NULL)
    {
        printf("Unable to open the file\n");
        return FAILURE;
    }

    // Read the words and insert them into the existing database
    char word[WORD_SIZE];
    int i = 0;
    int ch;

    while((ch = fgetc(fptr)) != EOF)
    {
        if(isalpha((unsigned char)ch))
        {
            if(i < WORD_SIZE - 1)
            {
                word[i] = tolower((unsigned char)ch);
                i++;
            }
        }
        else
        {
            if(i > 0)
            {
                word[i] = '\0';

                if(insert_word(word, temp->filename, hash_table) != SUCCESS)
                {
                    fclose(fptr);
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

        if(insert_word(word, temp->filename, hash_table) != SUCCESS)
        {
            fclose(fptr);
            return FAILURE;
        }
    }

    fclose(fptr);

    printf("Database updated successfully\n");

    return SUCCESS;
}
