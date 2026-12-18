#include "common.h"
#include "comp.h"

Huffman_code code_table[256];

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

    while((ch = fgetc(fptr)) != EOF)  // Creating Hash Table for frequency
    {
        ip_file->freq[(unsigned char)ch]++; 
        ip_file->total_bytes++; // increment frequency count of characters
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
    
    for(int i = 0; i < 256; i++)  // Print freuency of each characters
    {
        if(ip_file->freq[i] != 0)
        {
            printf("Byte: %3d | Frequency: %llu\n",i,(unsigned long long)ip_file->freq[i]);
        }
    }
    
    printf(GREEN"\n#1.Frequency analysis completed.\n"RESET);

    h->size = 0;

    h->arr = malloc(256*sizeof(*h->arr));

    if(h->arr == NULL)
    {
        return FAILED;
    }

    for(int i = 0 ; i<256 ; i++)   // Allocate Tree node for each characters , Based on frequency 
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

    tree *huffman_root = create_huffman_tree(h);  // Create Huffman tree using Mini Heap Which contains pointers of tree nodes 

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
    
    unsigned char code[256];

    memset(code_table,0,sizeof(code_table));

    create_huffman_code(huffman_root,code,0);  // Create Huffman codes for each characters using tree transversal

    uint64_t compressed_size = calculate_compressed_size(ip_file);

    if(compressed_size < ip_file->total_bytes)
    {
        printf(GREEN"\nHuffman compression will reduce file size.\n"RESET);
    }
    else
    {
        printf(GREEN"\nHuffman compression will increase file size.\n"RESET);
    }

    for(int i = 0; i < 256; i++)  // Print Huffman codes for each characters 
    {
        if(code_table[i].length > 0)
        {
            printf(YELLOW"Character: %c | Code: "RESET,i);

            for(int j = 0; j < code_table[i].length; j++)
            {
                printf(YELLOW"%d"RESET,code_table[i].Huff_code[j]);
            }

            printf("\n");
        }
    }
    
    bit_man Bit;

    Bit.op_file = fopen("compression.bin","wb");

    if(Bit.op_file == NULL)
    {
        printf(RED"\nCan't create output conpression file...!\n"RESET);
        return FAILED;
    }

    if(encode_header(ip_file,&Bit))
    {
        printf(GREEN"\nHeader encoded successfully...!\n"RESET);
    }
    else
    {
        printf(RED"\nFailed to encode Header...!\n"RESET);
        fclose(Bit.op_file);
        return FAILED;
    }

    memset(&Bit.buffer,0,sizeof(Bit.buffer));
    
    Bit.bit_count = 0;

    fptr = fopen(ip_file->fname,"rb");

    if(fptr == NULL)
    {
        printf(RED"\nCan't open file %s\n"RESET,ip_file->fname);
        fclose(fptr);
        return FAILED;
    }

    ch = 0;

    while((ch = fgetc(fptr)) != EOF)
    {
        write_huffcode(&Bit,&code_table[(unsigned char)ch]);

        if(ferror(fptr))
        {
            printf("Error while reading input file.\n");
            fclose(fptr);
            fclose(Bit.op_file);
            return FAILED;
        }
    }

    flush_bits(&Bit);

    fclose(fptr);
    fclose(Bit.op_file);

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

tree *create_huffman_tree(Mini_heap *h)
{
    if(h->size == 0)
    {
        return NULL;
    }

    if(h->size == 1)
    {
        return extract_min(h);
    }

    while(h->size > 1)
    {
        tree *left = extract_min(h);
        tree *right = extract_min(h);

        tree *parent_node = malloc(sizeof(tree));

        parent_node->ch = 0;
        parent_node->freq = left->freq + right->freq;
        parent_node->left = left;
        parent_node->right = right;

        insert_on_heap(h,parent_node); 
    }

    return extract_min(h);
}

void create_huffman_code(tree *root,unsigned char code[],int depth)
{
    if(root == NULL)
    {
        printf(RED"\nHuffman Code Creation Failed...!\n"RESET);
        return;
    }

    if(root->left == NULL && root->right == NULL)
    {
         if(depth == 0)
         {   
             code[0] = 0;
             depth = 1;
         }

         code_table[root->ch].length = depth;

         for(int i = 0 ; i<depth ; i++)
         {
             code_table[root->ch].Huff_code[i] = code[i]; 
         }

         return;
    }

    code[depth] = 0;

    create_huffman_code(root->left,code,depth+1);

    code[depth] = 1;

    create_huffman_code(root->right,code,depth+1);

    return ;
}

void write_huffcode(bit_man *Bit,Huffman_code *code)
{
   
    for(int i = 0 ; i < code->length ; i++)
    {
        write_bits(Bit,code->Huff_code[i]);
    }
}

void write_bits(bit_man *Bit,unsigned char code)
{
    Bit->buffer = (Bit->buffer << 1) | (code & 1) ;
    Bit->bit_count++;

    if(Bit->bit_count == 8)
    {
        fputc(Bit->buffer,Bit->op_file);
        Bit->buffer = 0;
        Bit->bit_count = 0;
    }
}

void flush_bits(bit_man *Bit)
{
    if(Bit->bit_count > 0)
    {
        Bit->buffer = (Bit->buffer) << (8 - Bit->bit_count);

        fputc(Bit->buffer,Bit->op_file);

        Bit->bit_count = 0;
        Bit->buffer = 0;
    }
}

status encode_header(input_file *ip_file,bit_man *Bit)
{
    uint8_t magic[] = "FZIP";

    if(fwrite(&magic,4,1,Bit->op_file) != 1)
    {
        return FAILED;
    }

    if(fwrite(&ip_file->total_bytes,sizeof(ip_file->total_bytes),1,Bit->op_file) != 1)
    {
        return FAILED;
    }

    uint16_t unique = 0;

    for(int i = 0 ; i<256 ; i++)
    {
        if(ip_file->freq[i] > 0 )
        {
            unique++;
        }
    }

    if(fwrite(&unique,sizeof(unique),1,Bit->op_file) != 1)
    {
        return FAILED;
    }

    uint8_t symbol = 0;
    uint64_t freq = 0;

    for(int i = 0 ; i<256 ; i++)
    {
        if(ip_file->freq[i] > 0)
        {
            symbol = (char)i;
            freq = (unsigned long)ip_file->freq[i];

            if(fwrite(&symbol,sizeof(symbol),1,Bit->op_file) != 1)
            {
                return FAILED;
            }

            if(fwrite(&freq,sizeof(freq),1,Bit->op_file) != 1)
            {
                return FAILED;
            }
        }
    }

    return SUCCESS;
}

uint64_t calculate_compressed_size(input_file *ip_file)
{
    uint64_t total_bits = 0;
    uint64_t unique = 0;

    // Calculate total Huffman encoded bits
    for(int i = 0; i < 256; i++)
    {
        if(ip_file->freq[i] != 0)
        {
            total_bits += ip_file->freq[i] * code_table[i].length;
            unique++;
        }
    }

    // Calculate header size
    uint64_t header_size = 4 + sizeof(ip_file->total_bytes) + sizeof(uint16_t) + (unique * (sizeof(uint8_t) + sizeof(uint64_t)));

    // Convert bits into bytes (round up)
    uint64_t encoded_size = (total_bits + 7) / 8;

    // Final compressed size
    uint64_t compressed_size = header_size + encoded_size;

    printf(YELLOW"\nCOMPRESSION SIZE ANALYSIS  : \n\n");

    printf("Original Size       : %zu bytes\n", ip_file->total_bytes);
    printf("Header Size         : %llu bytes\n",(unsigned long long)header_size);
    printf("Encoded Data Size   : %llu bytes\n",(unsigned long long)encoded_size);
    printf("Expected Final Size : %llu bytes\n"RESET,(unsigned long long)compressed_size);

    return compressed_size;
}