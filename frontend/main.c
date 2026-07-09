#include <stdio.h>
#include <stdlib.h>
#include "validate.h"
#include "tripsadt.h"  
#include "readcsv.h" 

#define ARG_ARCH_TRIP 1
#define ARG_ARCH_ZONE 2

//Usar la flag -I en gcc para indicar en que path estan los archivos a incluir

int main(int argc, char * argv[]){
    // Validaciones de argumentos
    VALERRCODES err;
    if ((err = validateArgs(argc, argv)) != OK) {
        return err;
    }

    signed long from_year_num;
    signed long to_year_num;
    if ((err = validate_year_gap(argc, argv, &from_year_num, &to_year_num)) != OK) {
        printf("ERROR %d: Anios o rango de anios invalido\n", err);
        return err;
    }
    
    // Una vez que se asegura que no hay errores con los parametros, se crea el tad
    tripsADT adt = newtripsADT();

    err = readLoadZones(argv[ARG_ARCH_ZONE], adt);
    // Validacion de errores. Se corta la ejecucion si no tiene sentido continuar. VER DE AGREGAR LOS DEL BACK TB
    if (validateLoadError(err)) {
        freeTripsADT(adt);
        return err;
    }
    
    // ACA IRIA LA FUNCION QUE CHEQUEA SI VINO VACIO ZONAS O ALGO ASI SI ES QUE VA
    
    if (addedZones(adt) > 0) {
        //aca iria las lineas 45-50
    }
    /*
    Y luego, el archivo de trips solo se levantaria si hay_zonas es verdadero. Si no, directo llamo a las queries
    */

    err = readLoadTrips(argv[ARG_ARCH_TRIP], adt);
    // VALIDACION DE ERRORES
    if (validateLoadError(err)) {
        freeTripsADT(adt);
        return err;
    }


    //llamado a las queries
    /*
    llamar secuencialmente a queries 1,2,3,4 del tad. Las queries ya crean los archivos de salida
    */

    freeTripsADT(adt);

    return OK;
}