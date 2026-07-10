#include <stdio.h>
#include <string.h>
#include "generate.h"

/*
 * Convierte un monto en centavos a un string con dos decimales, o "N/A" si es cero
 * Recibe:
 * dest, el buffer donde guarda la respuesta
 * size: tamaño máximo de dest
 * cents: monto en centavos para ser cambiado
 */
static void
avgToStr(char * dest, size_t size, long cents) {
    if (cents == 0) {
        snprintf(dest, size, "N/A");
    } else {
        snprintf(dest, size, "%ld.%02ld", cents / 100, cents % 100);
    }
}


/*
 * Genera los archivos .csv y .html para la Query 1 (viajes por zona) y la Query 2 (viaje más largo),
 * cada una con sus encabezados y datos correspondientes.
 * Reciben trips, un puntero al TAD que contiene la información guardada
 * y retorna OK si se pudo crear el archivo con exito y COULD_NOT_OPEN en caso de error
 */
static VALERRCODES
generateQ1_Q2(tripsADT trips) {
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
    int distancia;              
    fecha date;
    hora tiempo;
    char strCant[LENGTH_CUANTITY];
    char strFecha[LENGTH_DATE];
    char strMillas[LENGTH_MILES];

    toBegin_zonaInicial(trips);
    while (hasNext_zonaInicial(trips)) {
        current_zonaInicial(trips, zonaInicial);
       
        if (getLongestZonaFin(trips, zonaFinQ2, &distancia, &date, &tiempo) == ADT_OK) {
            snprintf(strFecha, LENGTH_DATE, "%02d/%02d/%04d %02d:%02d:%02d",
                     date.dia, date.mes, date.anio,
                     tiempo.hora, tiempo.minutos, tiempo.segundos);
            snprintf(strMillas, LENGTH_MILES, "%d.%02d", distancia / DIGITS_FOR_TRUNC, distancia % DIGITS_FOR_TRUNC);

            fprintf(csvQ2, "%s;%s;%s;%s\n", zonaInicial, zonaFinQ2, strFecha, strMillas);
            addHTMLRow(htmlQ2, zonaInicial, zonaFinQ2, strFecha, strMillas);
        }
       
        toBegin_zonaFinal(trips);
        while (hasNext_zonaFin(trips)) {
            getZonaFinData(trips, zonaFinQ1, &cantViajes);
            if (cantViajes > 0) {
                snprintf(strCant, LENGTH_CUANTITY, "%d", cantViajes);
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
 * Genera los archivos .csv y .html para la Query 3 con su encabezado correspondientes,
 * contiene los promedios de montos totales por barrio y hora de inicio, separando por si contenía peajes,
 * propinas, y cargos extra.
 * Reciben trips, un puntero al TAD que contiene la información guardada
 * y retorna OK si se pudo crear el archivo con exito y COULD_NOT_OPEN en caso de error
 */
static VALERRCODES
generateQ3(tripsADT trips) {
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
    long avgPropCents, avgPeajeCents, avgExtraCents;  
    char strPropinas[MAX_LENGTH_AVG];
    char strPeaje[MAX_LENGTH_AVG];
    char strExtra[MAX_LENGTH_AVG];
    char strHora[LENGTH_HOUR];

    toBegin_barrio(trips);
    while (hasNext_barrio(trips)) {
        if (current_barrio(trips, nombreBarrio) != ADT_ERR_NO_BOROUGH
            && strcmp(nombreBarrio, OUTSIDE_BOROUGH) != 0) {
            for (int h = 0; h < HOURS; h++) {
                int nA = 0;
                if (getBarrioData(trips, h, &avgPropCents, &avgPeajeCents, &avgExtraCents, &nA) == ADT_OK) {
                    if (nA != 1) {
                        avgToStr(strPropinas, MAX_LENGTH_AVG, avgPropCents);
                        avgToStr(strPeaje, MAX_LENGTH_AVG, avgPeajeCents);
                        avgToStr(strExtra, MAX_LENGTH_AVG, avgExtraCents);
                        snprintf(strHora, LENGTH_HOUR, "%d", h);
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
 * Genera los archivos .csv y .html para la Query 4 con su encabezados correspondientes,
 * indicando los metodos de pago que inician y finalizan en la misma zona
 * Recibe trips, un puntero al TAD que contiene la información guardada
 * y retorna OK si se pudo crear el archivo con exito y COULD_NOT_OPEN en caso de error
 */
static VALERRCODES
generateQ4(tripsADT trips) {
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
    long porcentaje_centesimas;             
    char strPorcentaje[LENGTH_PORCENTAJE];
    calcular_porcentajes(trips);
    for (int i = 0; i < PAYMENT_COUNT; i++) {
        if (getPagosData(trips, i, &porcentaje_centesimas, paymentType) == ADT_OK) {
            snprintf(strPorcentaje, LENGTH_PORCENTAJE, "%ld.%02ld%%", porcentaje_centesimas / DIGITS_FOR_TRUNC, porcentaje_centesimas % DIGITS_FOR_TRUNC);
            fprintf(csvQ4, "%s;%s\n", paymentType, strPorcentaje);
            addHTMLRow(htmlQ4, paymentType, strPorcentaje);
        }
    }

    fclose(csvQ4);
    closeHTMLTable(htmlQ4);
    return OK;
}


VALERRCODES
generate_queries(tripsADT trips) {
    if (trips == NULL) {
        return BACKEND_OUT_OF_MEMORY;
    }

    VALERRCODES check;

    check = generateQ1_Q2(trips);   
    if (check != OK) {
        return check;
    }

    check =  generateQ3(trips); 
    if (check != OK) {
        return check;
    }

    check = generateQ4(trips);  
    if (check != OK) {
        return check;
    }

    return OK;
}