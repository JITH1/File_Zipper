#ifndef ALL_H
#define ALL_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdint.h>

#define MAX_CHAR  100

typedef enum
{
    FAILED = 0 ,
    SUCCESS
}status; 

typedef enum
{
    NON = 0,
    COMP,
    DECOMP
}type;

typedef struct ip_file 
{
    char fname[MAX_CHAR];
    size_t total_bytes;
    uint64_t freq[256]; 
}input_file;

#define GREEN  "\033[1;32m"
#define RED    "\033[1;31m"
#define YELLOW "\033[1;33m"
#define RESET    "\033[0m"

extern char *ext[];

#endif

