#include "common.h"
#include "file.h"

char *ext[] = {".txt",".pdf",".jpg",".jpeg",".png",".doc",".docx",".c",".cpp",".h",".mp3",".mp4",".bin",NULL};

status validate_arguments(int argc,char *argv[])
{
    if(argc < 3)
    {
        printf(RED"\nInsufficient Number of Arguments...!\n"RESET);
        return FAILED;    
    }
    else if(argc > 3)
    {
        printf(RED"\nToo Many Arguments...!\n"RESET);
        return FAILED;
    }

    int n;
    
    if((n = operation_type(argv)) == COMP)
    {
        printf(YELLOW"\nThe selected operation is compression...!\n");
    }
    else if(n == DECOMP)
    {
        printf(YELLOW"\nThe selected operation is decompression...!\n");
    }
    else
    {
        printf(RED"\nInvalid Operation flag entered\nPlease enter valid operation...!\n"RESET);
        return FAILED;
    }
    
    char *str = strchr(argv[2],'.');

    if(!str)
    {
        printf(RED"\nInvalid file format entered...!\n"RESET);
        return FAILED;
    }
    
    int i = 0;

    while(ext[i] != NULL)
    {
        if(strcmp(ext[i],str) == 0)
        {
            printf(YELLOW"\nExtention Of File Need To Compress : %s\n",ext[i]);
            break;
        }

        i++;
    }
    
    if(ext[i] == NULL)
    {
        printf(RED"\nPlease enter a valid file format...!\n"RESET);
        return FAILED;
    }

    return SUCCESS;
}

type operation_type(char *argv[])
{ 

     if(strcmp(argv[1],"-c") == 0)
     {
        return COMP;
     }
     else if(strcmp(argv[1],"-d") == 0)
     {
        return DECOMP;
     }
     else
     {
        return NON;
     }

}

status validate_input_file(char *argv[],input_file *ip_file)
{
     
     FILE *fptr = fopen(argv[2],"rb");

     if(fptr == NULL)
     {
        printf(RED"\nCan't Open File Please Provide Valid File...!\n"RESET);
        return FAILED;
     }

     fseek(fptr,0,SEEK_END);

     if(ftell(fptr) == 0)
     {
        printf(RED"\nThe Given file is empty...!\nPlease Provide a valid file...!\n"RESET);
        return FAILED;
     }

     strcpy(ip_file->fname,argv[2]);

     printf(YELLOW"\nInput File Name Is Saved : %s\n"RESET,ip_file->fname);

     fclose(fptr);

     return SUCCESS;

}