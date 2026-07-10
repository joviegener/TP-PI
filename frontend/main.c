#include <stdio.h>
#include <stdlib.h>
#include "validate.h"
#include "tripsadt.h"
#include "readcsv.h"
#include "generate.h"

void print_error(VALERRCODES err);
VALERRCODES validate_load_gen_errors(VALERRCODES err);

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
        return err;
    }

    // Una vez que se asegura que no hay errores con los parametros, se crea el tad
    tripsADT adt = newtripsADT(from_year_num, to_year_num);
    if (adt == NULL) {
        print_error(BACKEND_OUT_OF_MEMORY);
        return BACKEND_OUT_OF_MEMORY;
    }

    err = readLoadZones(argv[ZONES_PATH], adt);
    // Validacion de errores. Se corta la ejecucion si no tiene sentido continuar. VER DE AGREGAR LOS DEL BACK TB
    if (validate_load_gen_errors(err)) {
        freeTripsADT(adt);
        return err;
    }

    // Si ya se sabe que no hay zonas, no habra viajes validos, asi que se evita leer ese archivo
    if (addedZones(adt) > 0) {
        err = readLoadTrips(argv[TRIPS_PATH], adt);
        // VALIDACION DE ERRORES
        if (validate_load_gen_errors(err)) {
            freeTripsADT(adt);
            return err;
        }
    }

    // Genera las salidas .csv y .html de todas las queries en una sola pasada por cada estructura
    err = generate_queries(adt);
    if (validate_load_gen_errors(err)) {
        freeTripsADT(adt);
        return err;
    }

    freeTripsADT(adt);

    return OK;
}