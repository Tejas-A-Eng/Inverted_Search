#include "main.h"

int insert_at_last(filenames_t **head, char *filename)
{
    //create a temporary pointer to traverse the list
    filenames_t *temp = *head;

    //check whether the filename is already present
    while(temp != NULL)
    {
        if(strcmp(temp->filename, filename) == 0)
        {
            return DUPLICATE;
        }

        temp = temp->link;
    }

    //allocate memory for the new node
    filenames_t *new = malloc(sizeof(filenames_t));

    if(new == NULL)
    {
        return FAILURE;
    }

    //copy the filename into the new node
    strcpy(new->filename, filename);

    //set the link of the new node to NULL
    new->link = NULL;

    // check whether the list is empty
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    // traverse to the last node
    temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    // connect the last node to the new node
    temp->link = new;

    return SUCCESS;
}