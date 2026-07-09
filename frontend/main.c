#include <stdio.h>
#include <stdlib.h>
#include "validate.h"
#include "tripsadt.h"  
#include "readcsv.h" 
#include "generatecsv.h"

//Usar la flag -I en gcc para indicar en que path estan los archivos a incluir

int main(int argc, char * argv[]){
    // Validaciones de argumentos
    VALERRCODES err;
    if ((err = validate_args_errors(argc, argv)) != OK) {
        return err;
    }

    signed long from_year_num;
    signed long to_year_num;
    if ((err = validate_year_gap(argc, argv, &from_year_num, &to_year_num)) != OK) {
        printf("ERROR %d: Anios o rango de anios invalido\n", err);
        return err;
    }
    
    // Una vez que se asegura que no hay errores con los parametros, se crea el tad
    tripsADT adt = newtripsADT(from_year_num, to_year_num);
    if (adt == NULL) {
        printf("Error %d: El backend no tiene espacio suficiente para almacenar la informacion\n", BACKEND_OUT_OF_MEMORY);
        return BACKEND_OUT_OF_MEMORY;
    }

    err = readLoadZones(argv[ZONES_PATH], adt);
    // Validacion de errores. Se corta la ejecucion si no tiene sentido continuar. VER DE AGREGAR LOS DEL BACK TB
    if (validate_load_errors(err)) {
        freeTripsADT(adt);
        return err;
    }
    
    // Si ya se sabe que no hay zonas, no habra viajes validos, asi que se evita leer ese archivo
    if (addedZones(adt) > 0) {
        err = readLoadTrips(argv[TRIPS_PATH], adt);
        // VALIDACION DE ERRORES
        if (validate_load_errors(err)) {
            freeTripsADT(adt);
            return err;
        }
    }

    //llamado a las queries
    /*
    llamar secuencialmente a queries 1,2,3,4 del tad. Las queries ya crean los archivos de salida
    */
    get_queries(adt);
    // Validar errores!!!!

    freeTripsADT(adt);

    return OK;
}