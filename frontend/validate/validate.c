#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "validate.h" 

/*
    Funcion que convierte el string year_str al anio correspondiente y lo guarda en year_number.
    Retorna OK si no hubo problemas, INVALID_YEAR si no se puede convertir a anio
*/
static VALERRCODES convert_str(char * year_str, signed long * year_number);


void
print_error(VALERRCODES err) {
    switch (err) {
    case INCORRECT_AMOUNT:
        printf("ERROR %d: Cantidad de argumentos invalida\n", err);
        break;
    case INVALID_YEAR:
        printf("ERROR %d: Se envio un anio invalido\n", err);
        break;
    case INVALID_RANGE:
        printf("ERROR %d: Se envio un rango de anios invalido\n", err);
        break;
    case COULD_NOT_OPEN:
        printf("ERROR %d: No se pudo abrir un archivo\n", err);
        break;
    case BACKEND_OUT_OF_MEMORY:
        printf("ERROR %d: El backend no tiene espacio suficiente para almacenar la informacion\n", err);
        break;
    /*case ADT_ERR_NO_BOROUGH:
        printf("ERROR %d: No se encontro un barrio\n", err);
    case ADT_PAGOS_OUT_OF_IDX:
        printf("ERROR %d: Metodo de pago inexistente\n", err);
    case ADT_ERR_NO_PAY:
        printf("ERROR %d: Metodo de pago \n", err);*/
    default:
        break;
    }
}


VALERRCODES
validate_args_amount(int argc) {
    if(argc > MAX_ARGS || argc < MIN_ARGS){
        return INCORRECT_AMOUNT;
    }
    return OK;
}


static VALERRCODES
convert_str(char * year_str, signed long * year_number) {
    char * endp;
    *year_number = strtol(year_str, &endp, BASE);

    // Si no llego al final es porque encontro un caracter que no fuera un numero durante la conversion
    if((*endp) != '\0'){
        return INVALID_YEAR;
    }
    return OK;
}

VALERRCODES
validate_year_gap(int argc, char * argv[], signed long *from_year_num, signed long *to_year_num) {
    // Primero se verifica si from_year y to_year fueron pasados como argumentos. Si se los pasa, seran el cuarto y quinto argumento
    if(argc <= MIN_ARGS) {
        // No se pasaron anios, retorna NO_YEAR_CODE (-1) en from_year y to_year, pues el tad usa nros negativos para dejar libre un parametro de anio
        *from_year_num = NO_YEAR_CODE;
        *to_year_num = NO_YEAR_CODE;
        return OK;
    }

    // En esta instancia, hay entre 4 (solo from year) y 5 argumentos (ambos).

    // Se verifica que el anio de inicio sea valido
    if(convert_str(argv[FROM_YEAR], from_year_num) != OK || *from_year_num < 0){
        return INVALID_YEAR;
    }

    // Si se pasaron exactamente cuatro y se llego hasta aca, se paso solo un anio valido, que es el de incio. Se marca entonces que no se especifica el anio de fin
    if(argc < MAX_ARGS) {
        *to_year_num = NO_YEAR_CODE;
        return OK;
    }

    // En esta instancia hay from_year y to_year.
    // El from_year ya esta convertido y es valido. Se convierte el to_year y los comapro
    if(argc == MAX_ARGS){
        // Primero se verifica que el to_year sea valido
        if(convert_str(argv[TO_YEAR], to_year_num) != OK || *to_year_num < 0){
            return INVALID_YEAR;
        }
        
        // Una vez que se sabe que ambos valores son anios validos, se verifica que el rango sea valido tambien
        if(*from_year_num > *to_year_num){
            return INVALID_RANGE;
        }
    }

    return OK;
}