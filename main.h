#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 10
#define FAILURE 11
#define NOT_FOUND 12
#define EMPTY 13
#define INVALID 14
#define DUPLICATE 15

#define WORD_SIZE 20
#define FNAME_SIZE 50
#define HASH_SIZE 97

typedef struct file
{
    char filename[WORD_SIZE];
    struct file *link;
} filenames_t;

typedef struct sub
{
    int word_count;
    char f_name[FNAME_SIZE];
    struct sub *link;
} subnode_t;

typedef struct mainnode
{
    int file_count;
    char word[WORD_SIZE];
    struct mainnode *next;
    subnode_t *link;
} mainnode_t;

int validate(*filename);
int insert_at_last(filenames_t **head, char *filename);

#endif