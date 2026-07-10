#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "../backend/tripsadt.h"
#include "../frontend/settings/valerrorcodes.h"
#include "../frontend/settings/gendefines.h"
#include "../extra/ctablelib/htmlTable.h"


// Defino los nombres de los archivos de salida HTML
#define FILE_NAME_Q1_HTML "query1.html"
#define FILE_NAME_Q2_HTML "query2.html"
#define FILE_NAME_Q3_HTML "query3.html"
#define FILE_NAME_Q4_HTML "query4.html"

// Se definen funciones para iterar con las zonas

// "Setea" al primer elemento para iterar
static void toBegin_zonaInicialLocal(tripsADT trips) {
    if (trips == NULL) {
        return;
    }
    trips->currentZoneIdx = 0;
}

// Verifica si hay un siguiente elemento, con el que va a recorrer
static int hasNext_zonaInicialLocal(tripsADT trips) {
    if (trips == NULL) {
        return 0;
    }
    return trips->currentZoneIdx < trips->zone_ammount;
}

// Pasa al siguiente elemento
static void next_zonaInicialLocal(tripsADT trips) {
    if (trips == NULL || !hasNext_zonaInicialLocal(trips)) {
        return;
    }
    trips->currentZoneIdx++;
}

static void toBegin_zonaFinalLocal(tripsADT trips) {
    if (trips == NULL) return;
    trips->currentZoneFinIdx = 0; 
}

static int hasNext_zonaFinLocal(tripsADT trips) {
    if (trips == NULL) return 0;
    return trips->currentZoneFinIdx < trips->arr_zonas_inicio[trips->currentZoneIdx]->zona_fin_ammount;
}

static void next_zonaFinLocal(tripsADT trips, char * zona_final, int * cantidad_viajes) {
    if (trips == NULL) {
        return;
    }
    size_t currentI = trips->currentZoneIdx;
    size_t currentF = trips->currentZoneFinIdx;
    
    // Extrae los datos de la posición actual 
    strcpy(zona_final, trips->arr_zonas_inicio[currentI]->arr_zonas_fin[currentF]->name);
    *cantidad_viajes = trips->arr_zonas_inicio[currentI]->arr_zonas_fin[currentF]->cant_viajes;
    
    // Avanza el índice para el próximo ciclo
    trips->currentZoneFinIdx++;
}


// Hago las funciones de iteradores para los barrios

static void toBegin_barrioLocal(tripsADT trips) {
    if (trips == NULL) {
        return;
    }
    trips->currentBarrioIdx = 0;
}

static int hasNext_barrioLocal(tripsADT trips) {
    if (trips == NULL) {
        return 0;
    }
    return trips->currentBarrioIdx < trips->barrio_ammount;
}

static void next_barrioLocal(tripsADT trips) {
    if (trips == NULL || !hasNext_barrioLocal(trips)) {
        return;
    }
    trips->currentBarrioIdx++;
}

static void current_zonaInicialLocal(tripsADT trips, char * name) {
    if (trips == NULL || trips->zone_ammount == 0 || trips->currentZoneIdx >= trips->zone_ammount) {
        return;
    }
    // Copia de forma segura el nombre de la zona actual en el string 'name'
    strcpy(name, trips->arr_zonas_inicio[trips->currentZoneIdx]->name);
}

static void current_barrioLocal(tripsADT trips, char * name) {
    if (trips == NULL || trips->barrio_ammount == 0 || trips->currentBarrioIdx >= trips->barrio_ammount) {
        return;
    }
    strcpy(name, trips->barrio_arr[trips->currentBarrioIdx]->name);
}


/*
    Para la 3era query: convierte un valor (el promedio) a un string. Si el valor es distinto de 0, es decir
    que en esa hora se cobro un cargo extra o un peaje, lo guarda en 'guardo'. Si no, marca N/A = not 
    available.
*/ 

static void str_or_num_local(char * guardo, double valor) {
    (valor != 0) ? sprintf(guardo, "%0.2f", valor) : sprintf(guardo, "N/A");
}


// Ahora genero los archivos HTML de cada una de las 4 queries.


// 1era Query
static VALERRCODES createQ1HTML(tripsADT trips, const char * file_name) {
    if (file_name == NULL) {
        return INVALID_NAME;
    }

    // Paso los encabezados directamente en newTable
    htmlTable table = newTable(file_name, 3, "pickUpZone", "dropOffZone", "totalTrips");
    if (table == NULL) {
        return BACKEND_OUT_OF_MEMORY;
    }

    char zonaInicial[MAX_LENGTH_ZONE];
    char zonaFinal[MAX_LENGTH_ZONE];
    int cantidad_viajes;

    toBegin_zonaInicialLocal(trips);
    while(hasNext_zonaInicialLocal(trips)) {
        current_zonaInicialLocal(trips, zonaInicial);
        toBegin_zonaFinalLocal(trips);

        while(hasNext_zonaFinLocal(trips)) {
            next_zonaFinLocal(trips, zonaFinal, &cantidad_viajes);
            if (cantidad_viajes > 0) {
                char strTotal[24];
                sprintf(strTotal, "%d", cantidad_viajes);
                addHTMLRow(table, zonaInicial, zonaFinal, strTotal);
            }
        }
        next_zonaInicialLocal(trips);
    }

    closeHTMLTable(table);
    return OK;
}


// 2da Query
static VALERRCODES createQ2HTML(tripsADT trips, const char * file_name) {
    if (file_name == NULL) {
        return INVALID_NAME;
    }

    htmlTable table = newTable(file_name, 4, "pickUpZone", "longestDropOffZone", "longestTripDate", "longestTripMiles");
    if (table == NULL) {
        return BACKEND_OUT_OF_MEMORY;
    }

    char zona_inicial[MAX_LENGTH_ZONE];
    char zona_final[MAX_LENGTH_ZONE];
    int distancia;
    fecha date;
    hora tiempo;

    toBegin_zonaInicialLocal(trips);
    while(hasNext_zonaInicialLocal(trips)) {
        current_zonaInicialLocal(trips, zona_inicial);
        if (strcmp(zona_inicial, OUTSIDE_ZONE) != 0) {
            if (getLongestZonaFin(trips, zona_final, &distancia, &date, &tiempo) == PASS) {
                char strFecha[50], strMillas[24];
                sprintf(strFecha, "%02d/%02d/%04d %02d:%02d:%02d", date.dia, date.mes, date.anio, tiempo.hora, tiempo.minutos, tiempo.segundos);
                sprintf(strMillas, "%d", distancia);

                addHTMLRow(table, zona_inicial, zona_final, strFecha, strMillas);
            }
        }
        next_zonaInicialLocal(trips);
    }
    closeHTMLTable(table);
    return OK;
}


// 3era Query
static VALERRCODES createQ3HTML(tripsADT trips, const char * file_name) {
    if (file_name == NULL) {
        return INVALID_NAME;
    }

    htmlTable table = newTable(file_name, 5, "pickUpBorough", "pickUpHour", "averageTips", "averageTolls", "averageExtraCharges");
    if (table == NULL) {
        return BACKEND_OUT_OF_MEMORY;
    }

    char nombre_barrio[MAX_LENGHT_BOROUGH];
    double prom_propinas, prom_peaje, prom_extra;
    char propinas[MAX_SIZE_EXTRAS];
    char peaje[MAX_SIZE_EXTRAS];
    char extra[MAX_SIZE_EXTRAS];

    toBegin_barrioLocal(trips);
    while(hasNext_barrioLocal(trips)) {
        current_barrioLocal(trips, nombre_barrio);
        if (strcmp(nombre_barrio, OUTSIDE_BOROUGH) != 0) {
            for (int i = 0; i < HOURS; i++) {
                int nA = 0;
                if (getBarrioData(trips, i, &prom_propinas, &prom_peaje, &prom_extra, &nA) == PASS) {
                    if (nA != 1) { 
                        str_or_num_local(propinas, prom_propinas);
                        str_or_num_local(peaje, prom_peaje);
                        str_or_num_local(extra, prom_extra);

                        char strHora[5];
                        sprintf(strHora, "%d", i);
                        addHTMLRow(table, nombre_barrio, strHora, propinas, peaje, extra);
                    }
                }
            }
        }
        next_barrioLocal(trips);
    }

    closeHTMLTable(table);
    return OK;
}


// 4ta Query
static VALERRCODES createQ4HTML(tripsADT trips, const char * file_name) {
    if (file_name == NULL) {
        return INVALID_NAME;
    }

    htmlTable table = newTable(file_name, 2, "paymentType", "percentage");
    if (table == NULL) {
        return BACKEND_OUT_OF_MEMORY;
    }

    for (int i = 0; i < PAYMENT_COUNT; i++) {
        char * payment_type = trips->arr_pagos[i]->name;
        double porcentaje = trips->arr_pagos[i]->porcentaje;

        char strPorc[32];
        sprintf(strPorc, "%0.2f%%", porcentaje);
        addHTMLRow(table, payment_type, strPorc);
    }
    closeHTMLTable(table);
    return OK;
}

// Ahora genera las 4 queries
VALERRCODES get_html_queries(tripsADT trips) {
    if (trips == NULL) {
        return BACKEND_OUT_OF_MEMORY;
    }

    VALERRCODES check;
    check = createQ1HTML(trips, FILE_NAME_Q1_HTML);
    if (check != OK) {
        return check;
    }

    check = createQ2HTML(trips, FILE_NAME_Q2_HTML);
    if (check != OK) {
        return check;
    }

    check = createQ3HTML(trips, FILE_NAME_Q3_HTML);
    if (check != OK) {
        return check;
    }

    check = createQ4HTML(trips, FILE_NAME_Q4_HTML);
    if (check != OK) {
        return check;
    }

    return OK;
}