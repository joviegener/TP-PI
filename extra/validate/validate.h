#include "errorcodes.h"
#include "format.h"

ERRCODES validate_args_ammount(int argc);

ERRCODES validate_year_gap(int argc, char * argv[], long *from_year_num, long *to_year_num);

static ERRCODES convert_str(char * year_str, char ** endp, long * year_number);

ERRCODES validate_csv_path(char * path);
