
#include "main.h"

// Save the database into a file
int save_db(mainnode_t *hash_table[])
{
    char filename[FNAME_SIZE];

    // Read the filename to save the database
    printf("Enter the filename to save: ");
    scanf("%49s", filename);

    // Open the file in write mode
    FILE *fptr = fopen(filename, "w");

    if(fptr == NULL)
    {
        printf("Unable to create the file\n");
        return FAILURE;
    }

    // Traverse the hash table
    for(int i = 0; i < HASH_SIZE; i++)
    {
        // Check whether the index is empty
        if(hash_table[i] != NULL)
        {
            mainnode_t *temp = hash_table[i];

            // Traverse the main node list
            while(temp != NULL)
            {
                // Write the hash index and word details
                fprintf(fptr, "#%d;%s;%d;",
                        i, temp->word, temp->file_count);

                // Traverse the sub node list
                subnode_t *sub_temp = temp->link;

                while(sub_temp != NULL)
                {
                    // Write filename and word count
                    fprintf(fptr, "%s;%d;",
                            sub_temp->f_name,
                            sub_temp->word_count);

                    sub_temp = sub_temp->link;
                }

                // End the record
                fprintf(fptr, "#\n");

                temp = temp->next;
            }
        }
    }

    // Close the file
    fclose(fptr);

    printf("Database saved successfully\n");

    return SUCCESS;
}

