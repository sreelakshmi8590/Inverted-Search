#include"inverted.h"

void Display_database(hash_t *arr)
{
    for(int i=0;i<26;i++)
    {
        mn_node *mtemp=arr[i].hash_link;
        if(mtemp==NULL)
            continue;
        while(mtemp)
        {
            printf("Index:%d | Word:%s | File Count:%d |",i,mtemp->word,mtemp->file_count);
            
            sb_node *stemp=mtemp->sub_link;
            while(stemp)
            {
                printf("File Name:%s | Word Count:%d\n",stemp->sub_fname,stemp->word_count);
                stemp=stemp->link;
            }
            printf("\n");
            mtemp=mtemp->main_link;
        }
        
    }
}