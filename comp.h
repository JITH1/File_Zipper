#ifndef COMP_H
#define COMP_H

typedef struct node
{
    unsigned char ch;
    uint64_t freq;

    struct node *left;
    struct node *right;
}tree; 

typedef struct heap
{
     tree **arr;
     int size ; 
}Mini_heap;

typedef struct type
{
    unsigned char Huff_code[256];
    int length;
}Huffman_code;

extern Huffman_code code_table[256];

status compress_input_file(input_file *ip_file,Mini_heap *h);
void insert_on_heap(Mini_heap *h,tree *ptr);
void heapify_up(Mini_heap *h,int index);
tree *extract_min(Mini_heap *h);
void heapify_down(Mini_heap *h,int index);
void build_heap(Mini_heap *h);
tree *create_huffman_tree(Mini_heap *h);
void create_huffman_code(tree *root,unsigned char code[],int depth);

#endif