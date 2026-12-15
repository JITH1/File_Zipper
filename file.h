#ifndef FILE_H
#define FILE_H

#include "common.h"

status validate_arguments(int argc,char *argv[]);
type operation_type(char *argv[]);
status validate_input_file(char *argv[],input_file *ip_file);

#endif