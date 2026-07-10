#include <stdio.h>
#include <stdlib.h>
#include "validate.h"
#include "tripsadt.h"
#include "readcsv.h"
#include "generate.h"


int main(int argc, char * argv[]) {
    // Validaciones de argumentos
    // Primero se valida la cantidad
    VALERRCODES err;
    if ((err = validate_args_amount(argc)) != OK) {
        print_error(err);
        return err;
    }

    // Ahora se validan los anios pasados si es que hubo
    signed long from_year_num;
    signed long to_year_num;
    if ((err = validate_year_gap(argc, argv, &from_year_num, &to_year_num)) != OK) {
        print_error(err);
        return err;
    }

    // Una vez que se asegura que no hay errores con los parametros, se crea el tad
    tripsADT adt = newtripsADT(from_year_num, to_year_num);
    if (adt == NULL) {
        print_error(BACKEND_OUT_OF_MEMORY);
        return BACKEND_OUT_OF_MEMORY;
    }

    // Una vez creado el tad, se cargan las zonas. Se verifica que no haya errores en este proceso
    err = readLoadZones(argv[ZONES_PATH], adt);
    if (err != OK) {
        print_error(err);
        freeTripsADT(adt);
        return err;
    }

    // Ahora se acrgan los viajes, verificando que no hayan errores
    err = readLoadTrips(argv[TRIPS_PATH], adt);
    if (err) {
        print_error(err);
        freeTripsADT(adt);
        return err;
    }
    
    // Genera las salidas .csv y .html de todas las queries en una sola pasada por cada estructura
    err = generate_queries(adt);
    if (err != OK) {
        print_error(err);
        freeTripsADT(adt);
        return err;
    }

    freeTripsADT(adt);

    return OK;
}