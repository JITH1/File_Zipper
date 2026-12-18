#ifndef DECOMP_H
#define DECOMP_H

#include "comp.h"

typedef struct comp
{
    uint8_t magic[4];
    uint64_t original_size;
    uint16_t unique_elements; 
}Decomp ;

status Decompress_file(input_file *ip_file,Decomp *extract);
status decode_comp_data(FILE *ip_file,bit_man *out_f,tree *root,uint64_t total_bytes);
status decode_character(FILE *ip_file, bit_man *out_f, tree *root);
status read_bit(FILE *ip_file, bit_man *out_f, int *bit);

#endif