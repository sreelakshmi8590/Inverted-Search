#include"inverted.h"

int Save_database(hash_t *arr,char *save_fname)
{
    FILE *fptr=fopen(save_fname,"w");
    if(fptr==NULL)
        return FAILURE;
    for(int i=0;i<26;i++)
    {
        mn_node *mtemp=arr[i].hash_link;
        while(mtemp)
        {
            
            fprintf(fptr,"Index:%d\tWord:%s\tFile Count:%d\t",i,mtemp->word,mtemp->file_count);
            sb_node *stemp=mtemp->sub_link;
            while(stemp)
            {
                fprintf(fptr,"File Name:%s\tWord Count:%d\n",stemp->sub_fname,stemp->word_count);
                stemp=stemp->link;
            }
            mtemp=mtemp->main_link;
        }        
    }
    fclose(fptr);
    printf("Database saved successfully in %s\n", save_fname);
}
