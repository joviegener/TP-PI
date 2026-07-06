#include <stdio.h>
#include <stdlib.h>
#include "validate.h"
//Usar la flag  -I en gcc para indicar en que path estan los archivos a incluir

int main(int argc, char * argv[]){
    
    //validaciones de argumentos.
    
    ERRCODES err;

    err = validate_args_ammount(argc);
    if(err != OK){
        printf("ERROR id: %d. Cantidad de argumentos invalida\n", err);
        return err;
    }

    if((err = validate_csv_path(argv[TRIP_PATH])) != OK){
        printf("ERROR id: %d. El path de viajes no es valido\n", err);
        return err;
    }

    if((err = validate_csv_path(argv[ZONES_PATH])) != OK){
        printf("Error id: %d. El path de zonas no es valido\n", err);
        return err;
    }

    signed long from_year_num;
    signed long to_year_num;
    err = validate_year_gap(argc, argv, &from_year_num, &to_year_num);
    if(err != OK ){
        printf("ERROR id: %d. anios o rango de anios invalido\n", err);
        return err;
    }

    //lectura de csv's.


    printf("No errores\n");
    return OK;
}