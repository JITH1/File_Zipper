#include "common.h"
#include "decomp.h"

status Decompress_file(input_file *ip_file,Decomp *extract)
{
    FILE *fptr = fopen(ip_file->fname,"rb");

    if(fptr == NULL)
    {
        printf(RED"\nCan't open %s\n"RESET,ip_file->fname);
        return FAILED;
    }

    if(fread(&extract->magic,4,1,fptr) != 1)
    {
        printf(RED"\nHeader mismatch...!\n"RESET);
        fclose(fptr);
        return FAILED;
    }

    if(memcmp(extract->magic,"FZIP",4) != 0)
    {
        printf(RED"\nMagic Code mismatch in the input file %s\n"RESET,ip_file->fname);
        fclose(fptr);
        return FAILED;
    }

    if(fread(&extract->original_size,8,1,fptr) != 1)
    {
        printf(RED"\nDecompression failed...!\n"RESET);
        fclose(fptr);
        return FAILED;
    }

    if(fread(&extract->unique_elements,2,1,fptr) != 1)
    {
        printf(RED"\nDecompression Failed...!\n"RESET);
        fclose(fptr);
        return FAILED;
    }

    unsigned char ch;

    memset(&ip_file->freq,0,sizeof(ip_file->freq));

    for(int i = 0 ; i < (int) extract->unique_elements ; i++)
    {
         if(fread(&ch,1,1,fptr) != 1)
         {
            printf(RED"\nDecompression Failed...!\n"RESET);
            fclose(fptr);
            return FAILED;
         }          
 
         if(fread(&ip_file->freq[ch],8,1,fptr) != 1)
         {
            printf(RED"\nDecompression Failed...!\n"RESET);
            fclose(fptr);
            return FAILED;
         }
    }

    uint64_t freq_total = 0;

    for(int i = 0 ; i<256 ; i++)
    {
        if(ip_file->freq[i] != 0)
        {
            freq_total += ip_file->freq[i];
        }
    }

    if(freq_total == extract->original_size)
    {
        printf(GREEN"\nOriginal size of the file is matched to frequency of bytes extracted...!\n"RESET);
    }
    else 
    {
        printf(RED"\nFrequency of bytes Mismatched...!\n"RESET);
        fclose(fptr);
        return FAILED;
    }

    Mini_heap h;

    h.size = 0;
    h.arr = malloc(256*sizeof(tree *));

    if(h.arr == NULL)
    {
        printf(RED"\nFailed to allocate array of huff tree...!\n"RESET);
        return FAILED;
    }

    for(int i = 0 ; i<256 ; i++)
    {
        if(ip_file->freq[i] != 0)
        {
            tree *ptr = (tree *)malloc(sizeof(tree));
            ptr->ch = i;
            ptr->freq = ip_file->freq[i];
            ptr->left = NULL;
            ptr->right = NULL;

            insert_on_heap(&h,ptr);
        }

    }

    tree *huffman_root = create_huffman_tree(&h);

    if(huffman_root == NULL)
    {
        printf(RED"\nHuffman tree creation failed...!\n"RESET);
        return FAILED;
    }
    else
    {
        printf(GREEN"\nHuffman tree creation Successfull....!\n");
        printf(YELLOW"\nRoot Frequency is : %llu\n\n",(unsigned long long)huffman_root->freq);
    }

    char name[50];

    printf(YELLOW"\nEnter the ouput decompressd file name : \n"RESET);
    scanf("%s",name);

    bit_man Bit;

    Bit.op_file = fopen(name,"wb");

    if(Bit.op_file == NULL)
    {
        printf(RED"\nCan't create output compressed file...!\n"RESET);
        return FAILED;
    }

    Bit.buffer = 0;
    Bit.bit_count = 0;
    
    if(decode_comp_data(fptr,&Bit,huffman_root,extract->original_size) == SUCCESS)
    {

        printf(GREEN"\nThe %s file decompressed successfully...!\n"RESET,ip_file->fname);
        printf(YELLOW"\nDecompressed file name %s\n"RESET,name);
    } 
    else
    {
        printf(RED"\nThe %s file decompression failed...!\n"RESET,name);
        fclose(Bit.op_file);
        return FAILED;
    }
    
    fclose(fptr);
    fclose(Bit.op_file);

    return SUCCESS;
}

status decode_comp_data(FILE *ip_file,bit_man *out_f,tree *root,uint64_t total_bytes)
{
    for(uint64_t i = 0 ; i < total_bytes ; i++)
    {
        if(decode_character(ip_file,out_f,root) == FAILED)
        {
            return FAILED;
        }

        if(fputc(out_f->ext_char,out_f->op_file) == EOF)
        {
            return FAILED;
        }
    }

    return SUCCESS;
}

status decode_character(FILE *ip_file, bit_man *out_f, tree *root)
{
    tree *current = root;

    if(current->left == NULL && current->right == NULL)
    {
        out_f->ext_char = current->ch;
        return SUCCESS;
    }

    while(current->left != NULL || current->right != NULL)
    {
        int bit = 0;

        if(read_bit(ip_file, out_f, &bit) == FAILED)
        {
            return FAILED;
        }

        if(bit == 0)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }

        if(current == NULL)
        {
            return FAILED;
        }
    }

    out_f->ext_char = current->ch;

    return SUCCESS;
}

status read_bit(FILE *ip_file, bit_man *out_f, int *bit)
{
    if(out_f->bit_count == 0)
    {
        int ch = fgetc(ip_file);

        if(ch == EOF)
        {
            return FAILED;
        }

        out_f->buffer = (unsigned char)ch;
        out_f->bit_count = 8;
    }

    *bit = (out_f->buffer >> (out_f->bit_count - 1)) & 1;

    out_f->bit_count--;

    return SUCCESS;
}

