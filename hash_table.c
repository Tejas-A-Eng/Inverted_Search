#include "main.h"

static int get_index(char *word)
{
    int index;

    // check whether the first character is an alphabet
    if(isalpha(word[0]))
    {
        index = tolower(word[0]) - 'a';
    }
    else
    {
        index = 26;
    }

    return index;
}

int insert_word(char *word, char *filename, mainnode_t *hash_table[])
{
    //somthing happen
    get_index(word);

     
    return SUCCESS;
}
