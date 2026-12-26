#include "main.h"

//check whether the filename has a valid extension
int validate(char *filename)
{

    //check if the filename is having atleast one character before extension
    if(strlen(filename) < 4)
    {
        return INVALID;
    }

    const char *dot = strrchr(filename, '.');

    //if the extension is not .txt return invalid
    if(dot == NULL || dot == filename || strcmp(dot, ".txt") != 0)
    {
        return INVALID;
    }

    //Open the File in the Read mode 
    FILE *fptr = fopen(filename, "r");

    // check whether the file is present or not
    if (fptr == NULL)
    {
        return NOT_FOUND;
    }

    if (fseek(fptr, 0, SEEK_END) != 0)
    {
        fclose(fptr);
        return INVALID;
    }
    long size = ftell(fptr);
    //Close the pointer 

    if (size == -1L) {
        perror("Error determining file size");
        fclose(fptr);
        return INVALID ;
    }
    fclose(fptr);

    if(size < 1)
    {
        return EMPTY;
    }

    return SUCCESS;
}