#include "main.h"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Please provide atleast one file\n");
        printf("Usage: ./is file1.txt file2.txt ...\n");
        return FAILURE;
    }

    for(int i = 1; i < argc; i++)
    {
        int res = validate(argv[i]);
        if( res == SUCCESS)
        {
            //save the name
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
}