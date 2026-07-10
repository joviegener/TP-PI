/*
ESTE ARCHIVO SOLO PERTENECE AL FRONT, LO VAN A USAR:
    main.c
    readcsv.c
    validateargs.c
    generatecsv.c
*/
#ifndef GEN_DEFINES_H
#define GEN_DEFINES_H

/*
Constantes simbolicas relacionadas con argumentos
*/

#define MAX_ARGS 5
#define MIN_ARGS 3
#define BASE 10
#define EOS '\0' //end of string
#define NO_YEAR_CODE -1
#define MAX_LENGTH_AVG 24

//indice de cada argumento en argv[]
typedef enum {FILE_NAME = 0, TRIPS_PATH, ZONES_PATH, FROM_YEAR, TO_YEAR} args_pos;

#define MENSAJE_FALTA_ESPACIO  "Error %d: El backend no tiene espacio suficiente para almacenar la informacion\n"
#define CSV_FILETYPE ".csv"
#define CSV_FILETYPE_LEN 4

/* 
    Macros que tienen que ver con los nombres de los archivos y los nombres que deben tener las columnas
*/
#define HEADERQ1    "pickUpZone;dropOffZone;totalTrips\n"
#define HEADERQ2    "pickUpZone;longestDropOffZone;longestTripDate;longestTripMiles\n"
#define HEADERQ3    "pickUpBorough;pickUpHour;avgTotalWithTips;avgTotalWithTolls;avgTotalWithExtraCharges\n"
#define HEADERQ4    "paymentType;sameZonePercentage\n"
#define FILE_NAME_Q1    "query1.csv"
#define FILE_NAME_Q2    "query2.csv"
#define FILE_NAME_Q3    "query3.csv"
#define FILE_NAME_Q4    "query4.csv"

/* Macros que se van a usar dentro de TAD y que difieren dependiendo si son de NY o CHI */
#define MAX_LENGTH_PAYMENT 16
#define MAX_SIZE_EXTRAS 4

#define HOURS 24

#ifdef NYC
    #define PAYMENT_COUNT 5
    #define MAX_LENGTH_ZONE 46
    #define MAX_LENGTH_BOROUGH 14
    #define OUTSIDE_ZONE "Outside of NYC"
    #define OUTSIDE_BOROUGH "N/A"
#elif defined (CHI)
    #define PAYMENT_COUNT 6
    #define MAX_LENGTH_ZONE 21
    #define MAX_LENGTH_BOROUGH 23
    #define OUTSIDE_ZONE "Outside of Chicago"
    #define OUTSIDE_BOROUGH "OUTSIDE OF CHICAGO"
#endif

#endif
