#ifndef VALIDATE_H
#define VALIDATE_H

#include "valerrorcodes.h"
#include "gendefines.h"


int validate_load_errors(VALERRCODES err);
void print_error(VALERRCODES err);
VALERRCODES validate_args_errors(int argc, char * argv[]);
VALERRCODES validate_year_gap(int argc, char * argv[], signed long *from_year_num, signed long *to_year_num);

#endif