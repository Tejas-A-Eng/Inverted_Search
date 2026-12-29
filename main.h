#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 10
#define FAILURE 11
#define NOT_FOUND 12
#define EMPTY 13
#define INVALID 14
#define DUPLICATE 15

#define WORD_SIZE 20
#define FNAME_SIZE 50
#define HASH_SIZE 27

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

int validate(char *filename);
int insert_at_last(filenames_t **head, char *filename);
int create_db(filenames_t *head, mainnode_t *hash_table[]);
int insert_word(char *word, char *filename, mainnode_t *hash_table[]);
void display_db(mainnode_t *hash_table[]);
void search_db(mainnode_t *hash_table[]);
int update_db(filenames_t **head, mainnode_t *hash_table[]);
int save_db(mainnode_t *hash_table[]);

#endif