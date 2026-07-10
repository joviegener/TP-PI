#ifndef GEN_DEFINES_H
#define GEN_DEFINES_H

/* Constantes simbolicas relacionadas con argumentos */
#define MAX_ARGS 5
#define MIN_ARGS 3
#define BASE 10
#define EOS '\0' //end of string
#define NO_YEAR_CODE -1
#define MAX_LENGTH_AVG 24

/* Indice de cada argumento en argv[] */
typedef enum {FILE_NAME = 0, TRIPS_PATH, ZONES_PATH, FROM_YEAR, TO_YEAR} args_pos;

/* Macros que tienen que ver con los nombres de los archivos y los nombres que deben tener las columnas */
#define HEADERQ1    "pickUpZone;dropOffZone;totalTrips\n"
#define HEADERQ2    "pickUpZone;longestDropOffZone;longestTripDate;longestTripMiles\n"
#define HEADERQ3    "pickUpBorough;pickUpHour;avgTotalWithTips;avgTotalWithTolls;avgTotalWithExtraCharges\n"
#define HEADERQ4    "paymentType;sameZonePercentage\n"
#define FILE_NAME_Q1    "query1.csv"
#define FILE_NAME_Q2    "query2.csv"
#define FILE_NAME_Q3    "query3.csv"
#define FILE_NAME_Q4    "query4.csv"

#define FILE_Q1_CSV  "query1.csv"
#define FILE_Q1_HTML "query1.html"
#define FILE_Q2_CSV  "query2.csv"
#define FILE_Q2_HTML "query2.html"
#define FILE_Q3_CSV  "query3.csv"
#define FILE_Q3_HTML "query3.html"
#define FILE_Q4_CSV  "query4.csv"
#define FILE_Q4_HTML "query4.html"

/* Titulos de columna (compartidos por el CSV y el HTML para que queden consistentes) */
#define COL_Q1_1 "pickUpZone"
#define COL_Q1_2 "dropOffZone"
#define COL_Q1_3 "totalTrips"

#define COL_Q2_1 "pickUpZone"
#define COL_Q2_2 "longestDropOffZone"
#define COL_Q2_3 "longestTripDate"
#define COL_Q2_4 "longestTripMiles"

#define COL_Q3_1 "pickUpBorough"
#define COL_Q3_2 "pickUpHour"
#define COL_Q3_3 "avgTotalWithTips"
#define COL_Q3_4 "avgTotalWithTolls"
#define COL_Q3_5 "avgTotalWithExtraCharges"

#define COL_Q4_1 "paymentType"
#define COL_Q4_2 "sameZonePercentage"

/* Encabezados del CSV, armados a partir de los titulos de columna */
#define HEADER_Q1 COL_Q1_1 ";" COL_Q1_2 ";" COL_Q1_3 "\n"
#define HEADER_Q2 COL_Q2_1 ";" COL_Q2_2 ";" COL_Q2_3 ";" COL_Q2_4 "\n"
#define HEADER_Q3 COL_Q3_1 ";" COL_Q3_2 ";" COL_Q3_3 ";" COL_Q3_4 ";" COL_Q3_5 "\n"
#define HEADER_Q4 COL_Q4_1 ";" COL_Q4_2 "\n"

/* Macros para la generacion de archivos */
#define MAX_LENGTH_PAYMENT 16
#define MAX_SIZE_EXTRAS 4
#define LENGTH_DATE 64
#define LENGTH_CUANTITY 16
#define LENGTH_MILES 24
#define LENGTH_HOUR 16
#define LENGTH_PORCENTAJE 32
#define DIGITS_FOR_TRUNC 100
#define HOURS 24

/* Macros que cambian de valor dependiendo de que ciudad que estamos analizando */
#ifdef NYC
    #define PAYMENT_COUNT 5
    #define MAX_LENGTH_ZONE 46
    #define MAX_LENGTH_BOROUGH 14
    #define OUTSIDE_ZONE "Outside of NYC"
    #define OUTSIDE_BOROUGH "N/A"
    #define CANT_METODOS_PAGO 5
#elif defined (CHI)
    #define PAYMENT_COUNT 6
    #define MAX_LENGTH_ZONE 21
    #define MAX_LENGTH_BOROUGH 23
    #define OUTSIDE_ZONE "Outside of Chicago"
    #define OUTSIDE_BOROUGH "OUTSIDE OF CHICAGO"
    #define CANT_METODOS_PAGO 6
#endif

#endif