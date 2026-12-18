#include "common.h"
#include "file.h"
#include "comp.h"
#include "decomp.h"

int main(int argc,char *argv[])
{

    int n;
    input_file ip_file ;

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
        Mini_heap h;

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
        Decomp extract;

        if(validate_input_file(argv,&ip_file))
        {
            printf(GREEN"\nInput file validation successfull...!\n"RESET);
        } 
        else
        {
            printf(RED"\nInput file validation failed...!\n"RESET);
            return 0;
        }

        if(Decompress_file(&ip_file,&extract))
        {
            printf(GREEN"\nThe Decompression for the file %s is completed...!\n"RESET,ip_file.fname);
        }
        else
        {
            printf(RED"\nDecompression failed...!\n"RESET);
        }
    }


    return 0;
}