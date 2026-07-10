#ifndef VALIDATE_H
#define VALIDATE_H

#include "valerrorcodes.h"
#include "gendefines.h"

void print_error(VALERRCODES err);

VALERRCODES validate_args_amount(int argc);

VALERRCODES validate_year_gap(int argc, char * argv[], signed long *from_year_num, signed long *to_year_num);

VALERRCODES validate_load_gen_errors(VALERRCODES err);

#endif