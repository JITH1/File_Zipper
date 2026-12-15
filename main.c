#include "common.h"
#include "file.h"
#include "comp.h"

int main(int argc,char *argv[])
{

    int n;

    input_file ip_file ;
    Mini_heap h;

    if(validate_arguments(argc,argv))
    {
        printf(GREEN"\nCommand line argument validation successfull...!\n"RESET);
    }
    else
    {
        printf(RED"\nCommand line argument validation failed...!\n");
        return 0;
    }

    if((n = operation_type(argv)) == COMP)
    {
        if(validate_input_file(argv,&ip_file))
        {
            printf(GREEN"\nInput file validation successfull...!\n"RESET);
        } 
        else
        {
            printf(RED"\nInput file validation failed...!\n"RESET);
            return 0;
        }
        
        if(compress_input_file(&ip_file,&h))
        {
            printf(GREEN"\nThe Compression for the file %s is completed...!\n"RESET,ip_file.fname);
        }
        else
        {
            printf(RED"\nCompression failed...!\n"RESET);
            return 0;
        }

    }
    else if(n == DECOMP)
    {

    }


    return 0;
}