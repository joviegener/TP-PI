#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "valerrorcodes.h"
#include "readcsv.h"
#include "tripsadt.h"

#define MAX_POR_LINEA 256 // versi lo agrandamos
#define DELIM ";"


static void
parsearLinea(char * row, char * columnas[], int max_columnas) {
    int i = 0;
    char * token = strtok(row, DELIM);
    while (token != NULL && i < max_columnas) {
        columnas[i++] = token;
        token = strtok(NULL, DELIM);
    }
}


static void
obtenerTiempo(char * columnas[], t_fecha * fecha, t_horario * horario) {
    fecha->dia = atoi(columnas[PDAY]);
    fecha->mes = atoi(columnas[PMONTH]);
    fecha->anio = atoi(columnas[PYEAR]);

    horario->hora = atoi(columnas[PHOUR]);
    horario->minuto = atoi(columnas[PMIN]);
    horario->segundo = OBTENER_SEGUNDOS(columnas);
}
 

VALERRCODES
readLoadZones(char * filename, tripsADT adt) {
    FILE * fileCsv = fopen(filename, "r");

    // Retorno si no se pudo abrir
    if (fileCsv == NULL) {
        return COULD_NOT_OPEN;
    }

    char row[MAX_POR_LINEA];
    // VALE LA PENA VERIFICAR SI ES VACIO? SI NO, SOLO SALTEO LA CABECERA. VER
    fgets(row, MAX_POR_LINEA, fileCsv); // se ignora la cabecera

    while(fgets(row, MAX_POR_LINEA, fileCsv)) {
        char * columnas[MAX_COLS_ZONES];

        parsearLinea(row, columnas, MAX_COLS_ZONES);

        // Prepara los datos para pasarle al adt, pasando de un string a lo que corresponda
        int id = atoi(columnas[ID]);
        char * zona = columnas[ZONE];
        char * barrio = columnas[BOROUGH];

        // VER LO DE LA VALIDACION DE ERRORES POR MEMORIA!!!!
        addZone(adt, id, zona, barrio);
    }

    fclose(fileCsv);
    return OK;
}


VALERRCODES
readLoadTrips(char * filename, tripsADT adt) {
    FILE * fileCsv = fopen(filename, "r");

    // Retorno si no se pudo abrir
    if (fileCsv == NULL) {
        return COULD_NOT_OPEN;
    }

    char row[MAX_POR_LINEA];
    fgets(row, MAX_POR_LINEA, fileCsv); // Se saltea la linea de cabecera

    while(fgets(row, MAX_POR_LINEA, fileCsv)) {
        char * columnas[MAX_COLS_TRIPS];
        
        parsearLinea(row, columnas, MAX_COLS_TRIPS);

        // Se preparan los datos. Las macros son usadas en casos donde haya que normalizar
        t_fecha fecha;
        t_horario horario;
        
        obtenerTiempo(columnas, &fecha, &horario);

        int dur_min = atoi(columnas[DUR_MIN]);
        double trip_dist = OBTENER_DISTANCIA(columnas);

        int id_zi = atoi(columnas[ZI_ID]);
        int id_zf = atoi(columnas[ZF_ID]);

        char * payment_type = columnas[PAYMENT_TYPE];

        int has_tips = HUBO_TIPS(columnas);
        int has_tolls = HUBO_TOLLS(columnas);
        int has_extra = HUBO_EXTRA(columnas);

        double total_amount = atof(columnas[TOTAL]);

        // Se pasa la informacion al adt. NOSOTROS: VER LA VALIDACION DE ERROR
        registerTripData(adt, &fecha, &horario, dur_min, trip_dist, id_zi, id_zf, payment_type, has_tips, has_tolls, has_extra, total_amount);
    }

    fclose(fileCsv);
    return OK;
}