#ifndef READCSV_H
#define READCSV_H

#include "tripsadt.h"

#define CANT_PIES 5280
#define VACIO 0

/* Definicion de los ordenes de las columnas en los archivos csv y sus normalizaciones */
#ifdef NYC
    typedef enum {ID = 0, BOROUGH, ZONE} ORDEN_ZONES;
    typedef enum {PDAY = 0, PMONTH, PYEAR, PHOUR, PMIN, PSEC, DUR_MIN, DIST_MILES, ZI_ID, ZF_ID, PAYMENT_TYPE, TIPS, TOLLS, EXTRA, SUBTOTAL, TOTAL} ORDEN_TRIPS;
    char * metodos_de_pago[] = {"Credit card", "Cash", "Dispute", "Flex Fare trip", "No charge"};
    #define CANT_METODOS_PAGO 5
    #define MAX_COLS_ZONES (ZONE + 1)    
    #define MAX_COLS_TRIPS (TOTAL + 1)
    #define OBTENER_DISTANCIA(columnas) (atof(columnas[DIST_MILES]))
    #define OBTENER_SEGUNDOS(columnas) (atoi(columnas[PSEC]))
    #define HUBO_TIPS(columnas) (atoi(columnas[TIPS]))
    #define HUBO_TOLLS(columnas) (atoi(columnas[TOLLS]))
    #define HUBO_EXTRA(columnas) (atoi(columnas[EXTRA]))
#elif defined(CHI)
    typedef enum {ID = 0, ZONE, BOROUGH} ORDEN_ZONES;
    typedef enum {PDAY = 0, PMONTH, PYEAR, PHOUR, PMIN, DUR_MIN, DIST_FEET, ZI_ID, ZF_ID, SUBTOTAL, TIPS, TOLLS, EXTRA, TOTAL, PAYMENT_TYPE} ORDEN_TRIPS;  
    char * metodos_de_pago[] = {"Credit Card", "Cash", "Dispute", "Mobile", "No Charge", "Prcard"};
    #define CANT_METODOS_PAGO 6
    #define MAX_COLS_ZONES (BOROUGH + 1)
    #define MAX_COLS_TRIPS (PAYMENT_TYPE + 1)
    #define OBTENER_DISTANCIA(columnas) (atof(columnas[DIST_FEET]) / CANT_PIES)
    #define OBTENER_SEGUNDOS(columnas) (VACIO)
    #define HUBO_TIPS(columnas) (columnas[TIPS][0] == 'Y' ? 1 : 0)
    #define HUBO_TOLLS(columnas) (columnas[TOLLS][0] == 'Y' ? 1 : 0)
    #define HUBO_EXTRA(columnas) (columnas[EXTRA][0] == 'Y' ? 1 : 0)
#endif

/*
    Funcion que recibe un archivo csv de zonas y carga los datos de todas las zonas en tripsADT
    Retorna OK si no hubo problemas, COULD_NOT_OPEN si no se pudo abrir el archivo, BACKEND_OUT_OF_MEMORY si no hay espacio suficiente en el tad para almacenar la informacion
*/
VALERRCODES readLoadZones(char * filename, tripsADT adt);

/*
    Funcion que recibe un archivo csv de viajes y carga los datos de todos los viajes en tripsADT
    Retorna OK si no hubo problemas, COULD_NOT_OPEN si no se pudo abrir el archivo, BACKEND_OUT_OF_MEMORY si no hay espacio suficiente en el tad para almacenar la informacion
*/
VALERRCODES readLoadTrips(char * filename, tripsADT adt);

#endif