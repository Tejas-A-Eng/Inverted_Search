#include "main.h"



static int read_datafile(FILE *fptr, char *filename,
                         mainnode_t *hash_table[])
{
    char *end = fptr;
    char *start = fptr
    // read the words
    while(start)
    {
        while (end != ' ' || end != NULL)
        {
            end++;
        }
        char word[end - start];
        int i = 0;
        while(fptr <= end)
        {
            word[i] = start;
            fptr++ ; 
            i++
        }
            
        // insert the words
        int insert_word( word, filename. hashtable[]);
        if(end != NULL)
        {
            end++;
            start++;
        }
        
    }                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         word, filename, hash_table[])

    return SUCCESS;
}

int create_db(filenames_t *head, mainnode_t *hash_table[])
{
    //file name head is null or not required as it is validate in the main funtion only
    filenames_t *file_name = head;

    while (file_name)
    {
        FILE *fptr = fopen(filename, "r");
        
        read_datafile(fptr, file_name, hash_table);

        fclose(fptr);

        file_name = file_name->link;
    }
    
    return SUCCESS;
}