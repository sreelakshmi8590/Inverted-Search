#include"inverted.h"

void Create_database(hash_t *HT)
{
    for(int i=0;i<27;i++)
    {
        HT[i].indx=i;
        HT[i].hash_link=NULL;
    }
}
int get_indx(char *word)
{
    if(word[0]>='a' && word[0]<='z')
        return word[0] - 'a';
    else if(word[0]>='A' && word[0]<='Z')
        return word[0] - 'A';
    else 
        return FAILURE;
}
char insert_word(hash_t *arr, flist **head,int indx, char *word, char *filename)
{
    mn_node *mtemp=arr[indx].hash_link;
    mn_node *mprev=NULL;
    //create main node when indx==NULL
    if(arr[indx].hash_link==NULL)
    {
        //creation of main node
        sb_node *sb_new=malloc(sizeof(sb_node));
        mn_node *m_new=malloc(sizeof(mn_node));
        if(m_new == NULL || sb_new == NULL)
        {
            printf("Memory allocation failed\n");
            return FAILURE;
        }
        strcpy(m_new->word,word);
        m_new->file_count=1;
        m_new->sub_link=sb_new;
        m_new->main_link=NULL;

        //creation of subnode
        
        strcpy(sb_new->sub_fname,filename);
        sb_new->word_count=1;
        sb_new->link=NULL;

        arr[indx].hash_link=m_new;
        printf("Created Database successfully\n");
        return SUCCESS;
    }

    else
    {
        //traverse main nodes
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
        
    }
    
    sb_node *sb_new = malloc(sizeof(sb_node));
    mn_node *m_new = malloc(sizeof(mn_node));


    strcpy(m_new->word, word);
    m_new->file_count = 1;
    m_new->sub_link = sb_new;
    m_new->main_link = NULL;


    strcpy(sb_new->sub_fname, filename);
    sb_new->word_count = 1;
    sb_new->link = NULL;


    mprev->main_link = m_new; // attach at end
    printf("Created Database successfully\n");
    return SUCCESS;
    
}
