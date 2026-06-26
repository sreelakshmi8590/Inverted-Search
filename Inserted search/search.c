#include"inverted.h"
int Search_database(hash_t *arr,char *search_word,int indx)
{
    mn_node *mtemp=arr[indx].hash_link;
    if(mtemp==NULL)
    {
        printf("word is not found in database");
        return FAILURE;
    }
    else
    {
        while(mtemp)
        {
            if(strcmp(mtemp->word,search_word)==0)
            {
                printf("Index:%d | Word:%s | File Count:%d |",indx,mtemp->word,mtemp->file_count);
                return SUCCESS;
            }
            sb_node *stemp=mtemp->sub_link;
            while(stemp)
            {
                printf("File Name:%s | Word Count:%d\n",stemp->sub_fname,stemp->word_count);
                stemp=stemp->link;
            }
            printf("\n");
            mtemp=mtemp->main_link;
        }
        printf("Word \"%s\" not found in database\n", search_word);
        return FAILURE;
    }
}