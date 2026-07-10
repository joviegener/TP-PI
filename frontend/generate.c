/*
 * generate.c
 * Front-end de generacion de salidas. Recorre el TAD y produce, en una sola
 * pasada por cada estructura, los archivos .csv y .html de cada query.
 *
 * Los valores que se truncan a 2 decimales (promedios de Q3 y porcentajes de
 * Q4) los recibe del TAD ya calculados en enteros: centavos en Q3 y centesimas
 * de porcentaje en Q4. De esta forma la truncacion es exacta y en el front-end
 * no interviene ningun numero real.
 *
 * Autores: TODO completar
 * Version: 2.0
 * Fecha de creacion: TODO completar
 */

#include "generate.h"
#include "gendefines.h"
#include "htmlTable.h"

#include <stdio.h>
#include <string.h>

/* Nombres de los archivos de salida */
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

/*
 * Escribe en 'dest' un promedio recibido en centavos (entero) con el formato
 * "entero.decimales". Si 'cents' es 0 se interpreta como "sin datos" (no hubo
 * viajes con esa condicion) y se escribe "N/A". La separacion en parte entera y
 * decimal es una division entera, por lo que es exacta.
 */
static void avgToStr(char * dest, size_t size, long cents) {
    if (cents == 0) {
        snprintf(dest, size, "N/A");
    } else {
        snprintf(dest, size, "%ld.%02ld", cents / 100, cents % 100);
    }
}

/*
 * Query 1 y Query 2: se recorren las zonas de inicio una sola vez y se escriben
 * en simultaneo los 4 archivos (csv y html de cada query).
 */
static VALERRCODES generateZoneQueries(tripsADT trips) {
    FILE * csvQ1 = fopen(FILE_Q1_CSV, "w");
    FILE * csvQ2 = fopen(FILE_Q2_CSV, "w");
    if (csvQ1 == NULL || csvQ2 == NULL) {
        if (csvQ1 != NULL) {
            fclose(csvQ1);
        }
        if (csvQ2 != NULL) {
            fclose(csvQ2);
        }
        return COULD_NOT_OPEN;
    }

    htmlTable htmlQ1 = newTable(FILE_Q1_HTML, 3, COL_Q1_1, COL_Q1_2, COL_Q1_3);
    htmlTable htmlQ2 = newTable(FILE_Q2_HTML, 4, COL_Q2_1, COL_Q2_2, COL_Q2_3, COL_Q2_4);
    if (htmlQ1 == NULL || htmlQ2 == NULL) {
        fclose(csvQ1);
        fclose(csvQ2);
        if (htmlQ1 != NULL) {
            closeHTMLTable(htmlQ1);
        }
        if (htmlQ2 != NULL) {
            closeHTMLTable(htmlQ2);
        }
        return COULD_NOT_OPEN;
    }

    fputs(HEADER_Q1, csvQ1);
    fputs(HEADER_Q2, csvQ2);

    char zonaInicial[MAX_LENGTH_ZONE];
    char zonaFinQ1[MAX_LENGTH_ZONE];
    char zonaFinQ2[MAX_LENGTH_ZONE];
    int cantViajes;
    int distancia;              /* distancia del viaje mas largo en centesimas de milla */
    fecha date;
    hora tiempo;
    char strCant[16];
    char strFecha[64];
    char strMillas[24];

    toBegin_zonaInicial(trips);
    while (hasNext_zonaInicial(trips)) {
        current_zonaInicial(trips, zonaInicial);

        /* Query 2: la zona "Outside" ya la excluye el back-end; para esa zona
         * (o si no hay viaje valido) getLongestZonaFin retorna distinto de ADT_OK */
        if (getLongestZonaFin(trips, zonaFinQ2, &distancia, &date, &tiempo) == ADT_OK) {
            snprintf(strFecha, sizeof(strFecha), "%02d/%02d/%04d %02d:%02d:%02d",
                     date.dia, date.mes, date.anio,
                     tiempo.hora, tiempo.minutos, tiempo.segundos);
            /* La distancia ya viene en centesimas de milla: se parte en entero y decimal */
            snprintf(strMillas, sizeof(strMillas), "%d.%02d", distancia / 100, distancia % 100);

            fprintf(csvQ2, "%s;%s;%s;%s\n", zonaInicial, zonaFinQ2, strFecha, strMillas);
            addHTMLRow(htmlQ2, zonaInicial, zonaFinQ2, strFecha, strMillas);
        }

        /* Query 1: se recorren todas las zonas de fin de esta zona de inicio */
        toBegin_zonaFinal(trips);
        while (hasNext_zonaFin(trips)) {
            getZonaFinData(trips, zonaFinQ1, &cantViajes);
            /* Si el total de viajes es 0 la fila no se lista */
            if (cantViajes > 0) {
                snprintf(strCant, sizeof(strCant), "%d", cantViajes);
                fprintf(csvQ1, "%s;%s;%s\n", zonaInicial, zonaFinQ1, strCant);
                addHTMLRow(htmlQ1, zonaInicial, zonaFinQ1, strCant);
            }
            next_zonaFin(trips);
        }
        next_zonaInicial(trips);
    }

    fclose(csvQ1);
    fclose(csvQ2);
    closeHTMLTable(htmlQ1);
    closeHTMLTable(htmlQ2);
    return OK;
}

/*
 * Query 3: se recorren los barrios una sola vez y se escriben en simultaneo el
 * csv y el html. Los promedios llegan del TAD ya truncados y en centavos.
 */
static VALERRCODES generateBoroughQuery(tripsADT trips) {
    FILE * csvQ3 = fopen(FILE_Q3_CSV, "w");
    if (csvQ3 == NULL) {
        return COULD_NOT_OPEN;
    }

    htmlTable htmlQ3 = newTable(FILE_Q3_HTML, 5,
                                COL_Q3_1, COL_Q3_2, COL_Q3_3, COL_Q3_4, COL_Q3_5);
    if (htmlQ3 == NULL) {
        fclose(csvQ3);
        return COULD_NOT_OPEN;
    }

    fputs(HEADER_Q3, csvQ3);

    char nombreBarrio[MAX_LENGTH_BOROUGH];
    long avgTipsCents, avgTollsCents, avgExtraCents;   /* promedios en centavos */
    char strPropinas[MAX_LENGTH_AVG];
    char strPeaje[MAX_LENGTH_AVG];
    char strExtra[MAX_LENGTH_AVG];
    char strHora[16];

    toBegin_barrio(trips);
    while (hasNext_barrio(trips)) {
        /* Solo se consideran los barrios dentro de la ciudad */
        if (current_barrio(trips, nombreBarrio) != ADT_ERR_NO_BOROUGH
            && strcmp(nombreBarrio, OUTSIDE_BOROUGH) != 0) {
            for (int h = 0; h < HOURS; h++) {
                int nA = 0;
                if (getBarrioData(trips, h, &avgTipsCents, &avgTollsCents, &avgExtraCents, &nA) == ADT_OK) {
                    /* nA == 1 indica que las tres condiciones son N/A: esa fila no se lista */
                    if (nA != 1) {
                        avgToStr(strPropinas, MAX_LENGTH_AVG, avgTipsCents);
                        avgToStr(strPeaje, MAX_LENGTH_AVG, avgTollsCents);
                        avgToStr(strExtra, MAX_LENGTH_AVG, avgExtraCents);
                        snprintf(strHora, sizeof(strHora), "%d", h);

                        fprintf(csvQ3, "%s;%s;%s;%s;%s\n",
                                nombreBarrio, strHora, strPropinas, strPeaje, strExtra);
                        addHTMLRow(htmlQ3, nombreBarrio, strHora, strPropinas, strPeaje, strExtra);
                    }
                }
            }
        }
        next_barrio(trips);
    }

    fclose(csvQ3);
    closeHTMLTable(htmlQ3);
    return OK;
}

/*
 * Query 4: se recorren los medios de pago una sola vez y se escriben en
 * simultaneo el csv y el html. El porcentaje llega del TAD en centesimas de
 * porcentaje (p. ej. 660 == 6.60%). El calculo y el orden (descendente por
 * porcentaje, desempate alfabetico) son responsabilidad del TAD.
 */
static VALERRCODES generatePaymentQuery(tripsADT trips) {
    FILE * csvQ4 = fopen(FILE_Q4_CSV, "w");
    if (csvQ4 == NULL) {
        return COULD_NOT_OPEN;
    }

    htmlTable htmlQ4 = newTable(FILE_Q4_HTML, 2, COL_Q4_1, COL_Q4_2);
    if (htmlQ4 == NULL) {
        fclose(csvQ4);
        return COULD_NOT_OPEN;
    }

    fputs(HEADER_Q4, csvQ4);

    char paymentType[MAX_LENGTH_PAYMENT];
    long centiPct;              /* porcentaje en centesimas: 660 se imprime como 6.60% */
    char strPorc[32];

    calcular_porcentajes(trips);
    for (int i = 0; i < PAYMENT_COUNT; i++) {
        if (getPagosData(trips, i, &centiPct, paymentType) == ADT_OK) {
            snprintf(strPorc, sizeof(strPorc), "%ld.%02ld%%", centiPct / 100, centiPct % 100);
            fprintf(csvQ4, "%s;%s\n", paymentType, strPorc);
            addHTMLRow(htmlQ4, paymentType, strPorc);
        }
    }

    fclose(csvQ4);
    closeHTMLTable(htmlQ4);
    return OK;
}

VALERRCODES generate_queries(tripsADT trips) {
    if (trips == NULL) {
        return BACKEND_OUT_OF_MEMORY;
    }

    VALERRCODES check;

    check = generateZoneQueries(trips);     /* Query 1 y Query 2 */
    if (check != OK) {
        return check;
    }

    check = generateBoroughQuery(trips);    /* Query 3 */
    if (check != OK) {
        return check;
    }

    check = generatePaymentQuery(trips);    /* Query 4 */
    if (check != OK) {
        return check;
    }

    return OK;
}