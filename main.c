
#include "main.h"
#include <unistd.h>

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Please provide atleast one file\n");
        printf("Usage: ./is file1.txt file2.txt ...\n");
        return FAILURE;
    }

    filenames_t *head = NULL;

    // Validate the files and store valid filenames in linked list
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

    // Initialize all hash table entries to NULL
    mainnode_t *hash_table[HASH_SIZE] = {NULL};

    // Database create flag
    int db_created = 0;

    // Declare the option variable
    int option;

    printf("\n===========================\n");
    printf("       INVERTED SEARCH");
    printf("\n===========================\n");

    while(1)
    {
        
        printf("\n1. Create Database");
        printf("\n2. Display Database");
        printf("\n3. Search Database");
        printf("\n4. Update Database");
        printf("\n5. Save Database");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &option);

        switch(option)
        {
            case 1:
                // Create the database
                if(db_created == 0)
                {
                    if(create_db(head, hash_table) == SUCCESS)
                    {
                        db_created = 1;
                        printf("Database created successfully\n");
                    }
                    else
                    {
                        printf("Database creation failure\n");
                    }
                }
                else
                {
                    printf("Database already created\n");
                }
                break;

            case 2:
                // Display the database
                if(db_created == 1)
                {
                    // Call display function
                    display_db(hash_table);
                }
                else
                {
                    printf("Database not created\n");
                }
                break;

            case 3:
                // Search the database
                if(db_created == 1)
                {
                    // Call search function
                    search_db(hash_table);
                }
                else
                {
                    printf("Database not created\n");
                }
                break;

            case 4:
                // Update the database
                if(db_created == 1)
                {
                    // Call update function
                    update_db(&head, hash_table);
                }
                else
                {
                    printf("Database not created\n");
                }
                break;

            case 5:
                // Save the database
                if(db_created == 1)
                {
                    // Call save function
                    save_db(hash_table);
                }
                else
                {
                    printf("Database not created\n");
                }
                break;

            case 6:
                printf("\n===========================\n");
                printf("         Exiting...");
                printf("\n===========================\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
        sleep(2);
    }
}
