#include <string.h>
#include <stdlib.h>
#include "validate.h" 

static VALERRCODES convert_str(char * year_str, char ** endp, signed long * year_number);

static VALERRCODES validate_args_amount(int argc);

static VALERRCODES validate_csv_path(char * path);

VALERRCODES
validate_year_gap(int argc, char * argv[], signed long *from_year_num, signed long *to_year_num){
    //si es solo from_year y to_year es NULL, solo verifico que from_year sea valido
    char * endp;

    //primero tengo que verificar si from_year y to_year fueron pasados como argumentos
    if(argc <= MIN_ARGS) {
        //no me pasaron gap de años, retorno -1 en from_year y to_year
        *from_year_num = NO_YEAR_CODE;
        *to_year_num = NO_YEAR_CODE;
        return OK;
    }

    //tengo mas de 3 args, puedo tene 4 (from_year) o 5 (from_year y to_year)
    if(convert_str(argv[FROM_YEAR], &endp, from_year_num) != OK || *from_year_num < 0){
        return INVALID_YEAR;
    }

    // Si me pasaron exactamente cuatro
    if(argc < MAX_ARGS) {
        *to_year_num = NO_YEAR_CODE;
        return OK;
    }

    //tengo argc == 5 osea hay from_year y to_year.
    //el from_year ya lo converti, y es valido. Convierto el to_year y los comapro
    if(argc == MAX_ARGS){
        if(convert_str(argv[TO_YEAR], &endp, to_year_num) == OK && *to_year_num >= 0){
            if(*from_year_num <= *to_year_num){
                return OK;
            }
        }
        return INVALID_YEAR;
    }

    return OK;
}

static VALERRCODES
validate_args_amount(int argc){
    if(argc > MAX_ARGS || argc < MIN_ARGS){
        return INCORRECT_AMOUNT;
    }
    return OK;
}

static VALERRCODES
convert_str(char * year_str, char ** endp, signed long * year_number){
 
    *year_number = strtol(year_str, endp, BASE);
    if(*(*endp) != '\0'){
        return INVALID_YEAR;
    }
    return OK;

}
 
static VALERRCODES
validate_csv_path(char * path){
    size_t path_len = strlen(path);

    if(path_len < CSV_FILETYPE_LEN){
        //si la longuitud del path es menor a la longuitud .csv
        return NOT_CSV;
    }

    //calcula la posicion donde deberia estar la extension .csv
    size_t file_extension_pos = path_len - CSV_FILETYPE_LEN;
    if(strcmp(path + file_extension_pos, CSV_FILETYPE) == 0){

        return OK;
    }
    return NOT_CSV; //si strstr devuelve null es porque no encontro el patron CSV_FILETYPE
}

int
validate_args_errors(int argc, char * argv[]) {
    VALERRCODES err;
    if((err = validate_args_amount(argc)) != OK){
        printf("ERROR %d: Cantidad de argumentos invalida\n", err);
    } else if((err = validate_csv_path(argv[TRIPS_PATH])) != OK){
        printf("ERROR %d: El path de viajes no es valido\n", err);
    } else if((err = validate_csv_path(argv[ZONES_PATH])) != OK){
        printf("Error %d: El path de zonas no es valido\n", err);
    }

    return err;
}

// Habria que agregar mas case para el resto de errores que pueda transmitir el back
int
validate_load_errors(VALERRCODES err) {
    int hubo_error = 1;
    switch (err) {
    case COULD_NOT_OPEN:
        printf("Error %d: No se pudo abrir el archivo\n", err);
        break;
    case BACKEND_OUT_OF_MEMORY:
        printf("Error %d: El backend no tiene espacio suficiente para almacenar la informacion\n", err);
        break;
    case OK:
        hubo_error = 0;
        break;
    default:
        break;
    }

    return hubo_error;
}