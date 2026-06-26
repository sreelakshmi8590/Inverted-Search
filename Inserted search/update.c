#include"inverted.h"
#include <ctype.h>

int Update_database(hash_t *arr,flist **head,char *updte_fname)
{
    char *ext = strrchr(updte_fname, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("File is not .txt format\n");
        return FAILURE;
    }
    FILE *fptr=fopen(updte_fname,"r");
    if(fptr==NULL)
    {
        printf("Unable to open file\n");
        return FAILURE;
    }
    fseek(fptr,0,SEEK_END);
    if(ftell(fptr)==0)
    {
        printf("File is empty\n");
        fclose(fptr);
        return FAILURE;
    }
    fseek(fptr,0,SEEK_SET);
    flist *new=malloc(sizeof(flist));
    if(new==NULL)
        return FAILURE;
    else
    {
        strcpy(new->filename,updte_fname);
        new->link=NULL;
    }
    if(*head==NULL)
    {
        *head=new;
    }
    else
    {
        flist *temp=*head;
        while(temp)
        {
            if(strcmp(temp->filename,updte_fname)==0)
            {
                printf("Duplicate file found\n");
                free(new);
                fclose(fptr);
                return FAILURE;
            }
            if (temp->link == NULL)
                break;
            temp = temp->link;
        }
        temp->link=new;
    }
    char word[50];
    while (fscanf(fptr, "%s", word) != EOF)
    {
        int i = 0;
        // convert to lowercase
        while (word[i])
        {
            word[i] = tolower(word[i]);
            i++;
        }
        int indx=get_indx(word);
        Upload_to_database(indx,word,arr,updte_fname);
    }
    fclose(fptr);
    printf("Database updated successfully from %s\n", updte_fname);
    return SUCCESS;
}

int Upload_to_database(int indx,char *word,hash_t *arr,char *filename)
{
    mn_node *mtemp=arr[indx].hash_link;
    mn_node *mprev=NULL;
    while(mtemp)
    {
        sb_node *stemp=mtemp->sub_link;
        sb_node *sprev=NULL;
        if(strcmp(mtemp->word,word)==0)
        {
            //traverse sub nodes
            while(stemp)
            {
                if(strcmp(stemp->sub_fname,filename)==0)
                {
                    stemp->word_count++;
                    return SUCCESS;
                }
                sprev=stemp;
                stemp=stemp->link;
            }
            //if the file is not exist we have to create another subnode
            sb_node *sb_new=malloc(sizeof(sb_node));
            strcpy(sb_new->sub_fname,filename);
            sb_new->word_count=1;
            sb_new->link=NULL;

            sprev->link=sb_new;
            mtemp->file_count++;
            return SUCCESS;
        }
        mprev = mtemp;
        mtemp = mtemp->main_link;
    }
    sb_node *sb_new = malloc(sizeof(sb_node));
    mn_node *m_new = malloc(sizeof(mn_node));


    strcpy(m_new->word, word);
    m_new->file_count = 1;
    m_new->sub_link = sb_new;
    m_new->main_link = arr[indx].hash_link;
    arr[indx].hash_link=m_new;

    strcpy(sb_new->sub_fname, filename);
    sb_new->word_count = 1;
    sb_new->link = NULL;
    return SUCCESS;
}