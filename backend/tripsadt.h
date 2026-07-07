#ifndef TRIPS_ADT_H
#define TRIPS_ADT_H

#include "payments.h"

typedef tripsCDT * tripsADT;

/*
Codigos de error que devuelve el adt (conocidos y utilizados por el front)
*/
typedef enum {ADT_OK = 0, ADT_ERR_MEM, ADT_ERR_ZONE, ADT_ERR_BOROUGH} ADTERRCODE;

tripsADT newtripsADT(void);

/*
Agrega una zona al array de zonas.
recibe un puntero a barrio 

alaracion para nosotros: 
    se agrega un PUNTERO a struct zona_inicio al array de zonas_inicio, no un struct
    
    DEVUELVE : 
        ->ERR_MEM si hubo algun problema al reservar memoria
        ->ERR_ZONE si hubo algun problema al agregar la zona

*/
ADTERRCODE addZone(tripsADT tripsadt, char * zone_name, barrio * b_inicio);

/*
Agrega un barrio al array de barrios y devuelve un puntero al barrio que agrego.
alaracion para nosotros: 
    se agrega un PUNTERO a struct barrio al array de barrios, no el struct 

retorna NULL si hubo algun error de asignacion

    DEVUELVE:
        ->NULL si hubo algun problema reservando memoria
        ->Puntero al barrio que agrego si todo salio bien.
*/
barrio * addBorough(tripsADT tripsadt, char * borough_name);


/*
liberan los recursos del array de zonas y barrio
*/
void freeZone(tripsADT tripsadt);
void freeBorough(tripsADT tripsadt);

#endif