#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "validate.h" 

static VALERRCODES convert_str(char * year_str, char ** endp, signed long * year_number);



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

VALERRCODES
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