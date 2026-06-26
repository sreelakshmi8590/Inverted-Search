#ifndef INV_H
#define INV_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define SUCCESS 0
#define FAILURE 1

typedef struct node
{
    char filename[20];
    struct node *link;
}flist;

typedef struct sub_node
{
    char sub_fname[50];
    int word_count;
    struct sub_node *link;//next subnode address
}sb_node;

typedef struct main_node
{
    int file_count;
    char word[100];
    struct sub_node *sub_link;//subnode address
    struct main_node *main_link;//next mainnode address
}mn_node;

typedef struct hash_tab
{
    int indx;
    struct main_node *hash_link;
}hash_t;

//function prototype
int validation(int argc,char *argv[],flist **head);
void Create_database(hash_t *HT);
int insert_at_last(flist **head, char *filename);
int get_indx(char *word);
char insert_word(hash_t *arr, flist **head,int indx, char *word, char *filename);
void Display_database(hash_t *arr);
int Search_database(hash_t *arr,char *search_word,int indx);
int Save_database(hash_t *arr,char *save_fname);
int Update_database(hash_t *arr,flist **head,char *updte_fname);
int Upload_to_database(int indx,char *word,hash_t *arr,char *filename);

#endif