#include "common.h"
#include "comp.h"

status compress_input_file(input_file *ip_file,Mini_heap *h)
{
    FILE *fptr = fopen(ip_file->fname,"rb");

    if(fptr == NULL)
    {
        printf(RED"\nThe input file compression failed...!\n"RESET);
        return FAILED;
    }

    int ch;

    ip_file->total_bytes = 0;
    
    memset(ip_file->freq,0,sizeof(ip_file->freq));

    while((ch = fgetc(fptr)) != EOF)
    {
        ip_file->freq[(unsigned char)ch]++;
        ip_file->total_bytes++;
    }

    if(ferror(fptr))
    {
        printf("Error while reading input file\n");
        fclose(fptr);
        return FAILED;
    }

    fclose(fptr);

    printf(YELLOW"\n===== BYTE FREQUENCIES =====\n");

    printf("\nInput File : %s\n",ip_file->fname);
    
    for(int i = 0; i < 256; i++)
    {
        if(ip_file->freq[i] != 0)
        {
            printf("Byte: %3d | Frequency: %llu\n",i,(unsigned long long)ip_file->freq[i]);
        }
    }
    
    printf(GREEN"\n#1.Frequency analysis completed.\n"RESET);

    h->size = 0;

    h->arr = malloc(256*sizeof(*h->arr));

    for(int i = 0 ; i<256 ; i++)
    {
        if(ip_file->freq[i] != 0)
        {
            tree *ptr = (tree *)malloc(sizeof(tree));
            ptr->ch = i;
            ptr->freq = ip_file->freq[i];
            ptr->left = NULL;
            ptr->right = NULL; 
            insert_on_heap(h,ptr);    
        } 
    }


    return SUCCESS;
    
}

void insert_on_heap(Mini_heap *h,tree *ptr)
{
     h->arr[h->size] = ptr;
     h->size++;
     
     heapify_up(h,h->size-1);
}

void heapify_up(Mini_heap *h,int index)
{
    int parent ;

    while(index > 0)
    {
        parent = (index-1)/2;

        if(h->arr[parent]->freq > h->arr[index]->freq)
        {
            tree *temp = h->arr[parent];
            h->arr[parent] = h->arr[index];
            h->arr[index] = temp;
        }
        else
        {
            break;
        }

        index = parent;
    }

}

tree *extract_min(Mini_heap *h)
{
    tree *min = h->arr[0];

    h->arr[0] = h->arr[h->size - 1];
    
    h->size--;

    if(h->size > 0)
    {
        heapify_down(h,0);
    }

    return min;
}

void heapify_down(Mini_heap *h,int index)
{
    int small = index;

    int left = (index*2) + 1 ;
    int right = (index*2) + 2;
    
    if(left < h->size && h->arr[left]->freq < h->arr[small]->freq)
    {
        small = left;
    }

    if(right < h->size && h->arr[right]->freq < h->arr[small]->freq)
    {
        small = right;
    }

    if(small != index)
    {
        tree *temp = h->arr[index];
        h->arr[index] = h->arr[small];
        h->arr[small] = temp ;

        heapify_down(h,small);
    }

}

void build_heap(Mini_heap *h)
{
    int index = (h->size/2) - 1;

    for(int i = index ; i>=0 ; i--)
    {
        heapify_down(h,i);
    }
}

