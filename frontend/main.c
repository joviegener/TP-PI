#include <stdio.h>
#include <stdlib.h>
#include "validate.h"
#include "tripsadt.h"
#include "errorcodes.h"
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
    //creo el new tad


    //lectura de csv's.
    /*
    -> va a llamar a una funcion read dentro de readcsv.c y readcsv va a hacer dos cosas
    1) Leer el archivo de zonas y llamar a funciones del tad para registrar esas zonas
    2) leer el archivo de viajes e idem y llamar a funciones del tad para registrar datos de los viajes para luego que lo usen las queries
    */

    //llamado a las queries
    /*
    llamar secuencialmente a queries 1,2,3,4 del tad. Las queries ya crean los archivos de salida
    */


    printf("No errores\n");
    return OK;
}