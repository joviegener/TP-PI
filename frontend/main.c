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

    long from_year_num;
    long to_year_num;
    err = validate_year_gap(argc, argv, &from_year_num, &to_year_num)
    if(err != OK ){
        printf("ERROR id: %d. Anios o rango de anios invalido\n")
    }








    return OK;
}