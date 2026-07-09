/*
ESTE ARCHIVO SOLO PERTENECE AL FRONT, LO VAN A USAR:
    main.c
    readcsv.c
    validateargs.c
*/

#ifndef GEN_DEFINES_H
#define GEN_DEFINES_H
/*
Archivo de constantes simbolicas para ambos tipos de ejecutables

*/


/*
Constantes simbolicas relacionadas con argumentos
*/

#define MAX_ARGS 5
#define MIN_ARGS 3
#define BASE 10
#define EOS '\0' //end of string
#define NO_YEAR_CODE -1

//indice de cada argumento en argv[]
typedef enum {FILE_NAME = 0, TRIPS_PATH, ZONES_PATH, FROM_YEAR, TO_YEAR} args_pos;

#define MENSAJE_FALTA_ESPACIO  "Error %d: El backend no tiene espacio suficiente para almacenar la informacion\n"

#define CSV_FILETYPE ".csv"
#define CSV_FILETYPE_LEN 4

#endif