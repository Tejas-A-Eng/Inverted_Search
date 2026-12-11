#include "main.h"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Please provide atleast one file\n");
        printf("Usage: ./is file1.txt file2.txt ...\n");
        return FAILURE;
    }

    filenames_t *head = NULL;


    for(int i = 1; i < argc; i++)
    {
        int res = validate(argv[i]);
        if(res == SUCCESS)
        {
            if(insert_at_last(&head, argv[i]) == SUCCESS)
            {
                printf("%s added successfully\n", argv[i]);
            }
            else
            {
                printf("Insertion failed\n");
            }
            
        }
        else if(res == NOT_FOUND)
        {
            printf("%s file not found\n", argv[i]);
        }
        else if(res == EMPTY)
        {
            printf("%s file is empty\n", argv[i]);
        }
        else
        {
            printf("%s file is invalid\n", argv[i]);
        } 
    }
    if(head == NULL)
    {
        printf("No valid files found\nExit...\n");
        return FAILURE;
    }


    // Initialize all hash table entries to NULL using {}
    mainnode_t *hash_table[HASH_SIZE] = {NULL};

    //Create the database
    if(create_db(head, hash_table)== SUCCESS)
    {

    }
    else
    {
        printf("Data base creation failure \n");
        return FAILURE;
    }
}