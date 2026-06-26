#include"inverted.h"
#include<stdio.h>
int main(int argc,char *argv[])
{
    flist *head=NULL;
    char word[20],op;
    validation(argc,argv,&head);

    hash_t arr[27];
    Create_database(arr);
    while(1)
    {
        printf("\n----------------Menu------------------\n");
        printf("\t1.Create Database\n");
        printf("\t2.Display Database\n");
        printf("\t3.Search Database\n");
        printf("\t4.Save Database\n");
        printf("\t5.Update Database\n");

        printf("Enter any option:");
        scanf("%c",&op);
        
        switch(op)
        {
            case '1':
            
                for(int i=1;i<argc;i++)
                {
                    FILE *fptr=fopen(argv[i],"r");
                    if(fptr == NULL)
                    {
                        printf("File %s not found\n", argv[i]);
                        continue;
                    }
                    while(fscanf(fptr,"%s",word)!=EOF)
                    {
                        int indx=get_indx(word);
                        if(indx >= 0 && indx < 26)
                            insert_word(arr,&head,indx,word,argv[i]);
                    }
                    fclose(fptr);
                }
                printf("Created Database successfully\n");
            break;

            case '2':
                Display_database(arr);   
            break;

            case '3':
                char search_word[20];
                printf("Enter the word to be searched:");
                scanf("%s",search_word);
                int indx=get_indx(search_word);
                if(indx < 0 || indx >= 26)
                {
                    printf("Invalid index for word!!!");
                    return FAILURE;
                }
                Search_database(arr,search_word,indx);
            break;

            case '4':
                char save_fname[20];
                printf("Enter the file name to be save:");
                scanf("%s",save_fname);
                Save_database(arr,save_fname);
            break;

            case '5':
                char updte_fname[20];
                printf("Enter the file name to be update:");
                scanf("%s",updte_fname);
                
                Update_database(arr,&head,updte_fname);
                Display_database(arr); 
            break;
                
            case '6':
                printf("Exiting program\n");
                return 0;
            default:
                printf("Invalid Option");
            break;
        }
    }

    
    
        
}
int validation(int argc,char *argv[],flist **head)
{
    char op;
    for(int i=1;i<argc;i++)
    {
        //check the extension of the file
        if(strstr(argv[i],".txt")!=NULL)
            printf("This is .txt file\n");
        else
            printf("This is not .txt file\n");

        //check the file is present or not
        FILE *fp=fopen(argv[i],"r");
        if(fp==NULL)
        {
            printf("File is not present\n");
            continue;
        }
        else
            printf("File is present\n");

        //check file is empty or not
        fseek(fp,0,SEEK_END);
        if(ftell(fp)==0)
        {
            printf("File is empty\n");
            continue;
        }
        else
            printf("File is not empty\n");

        if(insert_at_last(head,argv[i])==0)
        {
            printf("File has duplicate files\n");
            continue;
        }
        else
            printf("file has no duplicate\n");
        printf("Files are added to list\n");
        
    }
    
}
int insert_at_last(flist **head, char *filename)
{
    flist *new=malloc(sizeof(flist));
    if(new==NULL)
        return FAILURE;
    else
    {
        strcpy(new->filename,filename);
        new->link=NULL;
    }
    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }
    else
    {
        flist *temp=*head;
        while(temp->link!=NULL)
        {
            temp=temp->link;
        }
        temp->link=new;
    }
    return SUCCESS;
}