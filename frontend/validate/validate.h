#include "errorcodes.h"
#include "format.h"

ERRCODES validate_args_ammount(int argc);

ERRCODES validate_year_gap(int argc, char * argv[], long *from_year_num, long *to_year_num);


ERRCODES validate_csv_path(char * path);
