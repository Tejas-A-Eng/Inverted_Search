
#include "main.h"

static int get_index(char *word)
{
    int index;

    // check whether the first character is an alphabet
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

int insert_word(char *word, char *filename, mainnode_t *hash_table[])
{
    int index = get_index(word);

    // check whether the index is empty
    if(hash_table[index] == NULL)
    {
        // create a new main node
        mainnode_t *new_main = malloc(sizeof(mainnode_t));

        if(new_main == NULL)
        {
            return FAILURE;
        }

        // create a new sub node
        subnode_t *new_sub = malloc(sizeof(subnode_t));

        if(new_sub == NULL)
        {
            free(new_main);
            return FAILURE;
        }

        // update the main node
        strcpy(new_main->word, word);
        new_main->file_count = 1;
        new_main->next = NULL;
        new_main->link = new_sub;

        // update the sub node
        strcpy(new_sub->f_name, filename);
        new_sub->word_count = 1;
        new_sub->link = NULL;

        hash_table[index] = new_main;

        return SUCCESS;
    }

    // traverse the main node list
    mainnode_t *temp = hash_table[index];

    while(temp != NULL)
    {
        // check whether the word already exists
        if(strcmp(temp->word, word) == 0)
        {
            // traverse the sub node list
            subnode_t *sub_temp = temp->link;

            while(sub_temp != NULL)
            {
                // check whether the filename already exists
                if(strcmp(sub_temp->f_name, filename) == 0)
                {
                    // increment the word count
                    sub_temp->word_count++;
                    return SUCCESS;
                }

                sub_temp = sub_temp->link;
            }

            // create a new sub node for the new filename
            subnode_t *new_sub = malloc(sizeof(subnode_t));

            if(new_sub == NULL)
            {
                return FAILURE;
            }

            strcpy(new_sub->f_name, filename);
            new_sub->word_count = 1;
            new_sub->link = NULL;

            // insert the sub node at the end
            sub_temp = temp->link;

            while(sub_temp->link != NULL)
            {
                sub_temp = sub_temp->link;
            }

            sub_temp->link = new_sub;

            temp->file_count++;

            return SUCCESS;
        }

        temp = temp->next;
    }

    // word does not exist, create a new main node
    mainnode_t *new_main = malloc(sizeof(mainnode_t));

    if(new_main == NULL)
    {
        return FAILURE;
    }

    // create a new sub node
    subnode_t *new_sub = malloc(sizeof(subnode_t));

    if(new_sub == NULL)
    {
        free(new_main);
        return FAILURE;
    }

    // update the main node
    strcpy(new_main->word, word);
    new_main->file_count = 1;
    new_main->next = NULL;
    new_main->link = new_sub;

    // update the sub node
    strcpy(new_sub->f_name, filename);
    new_sub->word_count = 1;
    new_sub->link = NULL;

    // insert the main node at the end
    temp = hash_table[index];

    while(temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = new_main;

    return SUCCESS;
}
