
#include "main.h"

void display_db(mainnode_t *hash_table[])
{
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
                printf("[%d] [%s] %d file(s) : ",
                       i, temp->word, temp->file_count);

                // Traverse the sub node list
                subnode_t *sub_temp = temp->link;

                while(sub_temp != NULL)
                {
                    printf("file : %s : %d time(s)",
                           sub_temp->f_name, sub_temp->word_count);

                    sub_temp = sub_temp->link;

                    if(sub_temp != NULL)
                    {
                        printf(" : ");
                    }
                }

                printf("\n");

                temp = temp->next;
            }
        }
    }
}
