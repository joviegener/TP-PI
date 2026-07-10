#include <string.h>
#include <stdlib.h>
#include <stdio.h>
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
        print_error(INVALID_YEAR);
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
        print_error(INVALID_YEAR);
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

VALERRCODES
validate_args_errors(int argc, char * argv[]) {
    VALERRCODES err;
    if((err = validate_args_amount(argc)) != OK){
        print_error(err);
    }else if((err = validate_csv_path(argv[TRIPS_PATH])) != OK){
        print_error(err);
    }else if((err = validate_csv_path(argv[ZONES_PATH])) != OK){
        print_error(err);
    }

    return err;
}


VALERRCODES
validate_load_gen_errors(VALERRCODES err) {
    if (err) {
        print_error(err);
    }
    return err;
}


void
print_error(VALERRCODES err) {
    switch (err) {
    case INCORRECT_AMOUNT:
        printf("ERROR %d: Cantidad de argumentos invalida\n", err);
        break;
    case NOT_CSV:
        printf("Error %d: No se enviaron dos csv validos\n", err);
        break;
    case INVALID_YEAR:
        printf("ERROR %d: Rango de anios invalido\n", err);
        break;
    case INVALID_RANGE:
        printf("ERROR %d: Se envio un anio invalido\n", err);
        break;
    case COULD_NOT_OPEN:
        printf("Error %d: No se pudo abrir un archivo\n", err);
        break;
    case BACKEND_OUT_OF_MEMORY:
        printf("Error %d: El backend no tiene espacio suficiente para almacenar la informacion\n", err);
        break;
    default:
        break;
    }
}