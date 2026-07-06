#include "errorcodes.h"
#include "format.h"

/*
validacion de argumentos
*/
ERRCODES validate_arguments(int argc, char * argv[]);


/*
devuelve NOT_CSV si los path no son csv y OK si son .csv
*/
ERRCODES validate_csv_path(char * path);