#include "generatecsv.h"
#include <stdio.h>
#include <string.h>


/*
    Funciónes que van a crear el .csv 
   
*/
static VALERRCODES createQ1_Q2CSV(tripsADT trips, const char * file_name_Q1, const char * file_name_Q2);
static VALERRCODES createQ3CSV(tripsADT trips, const char * file_name);
static VALERRCODES createQ4CSV(tripsADT trips, const char * file_name);

static VALERRCODES createQ1_Q2CSV(tripsADT trips, const char * file_name_Q1, const char * file_name_Q2){

    FILE * fileQ1 = fopen(file_name_Q1, "w");
    FILE * fileQ2 = fopen(file_name_Q2, "w");
    if(fileQ1 == NULL || fileQ2 == NULL){//checkeo que se haya abierto el archivo
        return COULD_NOT_OPEN;
    }
    //imprimo el encabezado
    fprintf(fileQ1, HEADERQ1);
    fprintf(fileQ2, HEADERQ2);

    //creo variables donde voy a dejar todos los valores
    char zona_inicial[MAX_LENGTH_ZONE]; //mismo name para ambas queries
    
    char zona_final_Q1[MAX_LENGTH_ZONE];

    char longest_zona_fin_Q2[MAX_LENGTH_ZONE];


    int cantidad_viajes; //para la Q1

    //para la Q2
    int distancia;
    fecha date;
    hora tiempo;
    //comienzo desde el principio del vectro de zonas iniciales 
    toBegin_zonaInicial(trips);
    while(hasNext_zonaInicial(trips)){

        //guardo la current zona de inicio en la variable establecida
        current_zonaInicial(trips, zona_inicial);

        /*impresion de valores para la Q2*/
        if(strcmp(zona_inicial,OUTSIDE_ZONE) != 0){
            if(getLongestZonaFin(trips,longest_zona_fin_Q2,&distancia, &date, &tiempo)==ADT_OK){
            fprintf(fileQ2, "%s;%s;%d/%d/%d %d:%d:%d;%d\n", zona_inicial, longest_zona_fin_Q2, date.dia, date.mes, date.anio, tiempo.hora, tiempo.minutos, tiempo.segundos, distancia);            }
        }

        /*Impresion de valores para la Q1*/
        //recorro el vector de zonas de fin de esa zona de inicio
        toBegin_zonaFinal(trips);
        while(hasNext_zonaFin(trips)){
            getZonaFinData(trips, zona_final_Q1, &cantidad_viajes);
            fprintf(fileQ1, "%s;%s;%d\n",zona_inicial, zona_final_Q1, cantidad_viajes);
            next_zonaFin(trips);
        }
        next_zonaInicial(trips);
    }
    fclose(fileQ2);
    fclose(fileQ1);
    return OK;
}

static void str_or_num(char * guardo, size_t size, double valor){
    if (valor != 0)
        snprintf(guardo, size, "%0.2f", valor);
    else
        snprintf(guardo, size, "N/A");
}
static VALERRCODES createQ3CSV(tripsADT trips, const char * file_name){
    FILE * fileQ3 = fopen(file_name, "w");
    if(fileQ3 == NULL){//checkeo que se haya abierto el archivo
        return COULD_NOT_OPEN;
    }
    //imprimo el encabezado
    fprintf(fileQ3, HEADERQ3);
    char nombre_barrio[MAX_LENGTH_BOROUGH];
    double prom_propinas, prom_peaje, prom_extra;
    char propinas[MAX_LENGTH_AVG]; 
    char peaje[MAX_LENGTH_AVG];
    char extra[MAX_LENGTH_AVG];
    toBegin_barrio(trips);
    while(hasNext_barrio(trips)){
        
        if(current_barrio(trips, nombre_barrio) != ADT_ERR_NO_BOROUGH   && strcmp(nombre_barrio, OUTSIDE_BOROUGH) != 0){
            for(int i=0; i<HOURS;i++){
                int nA = 0;
                if(getBarrioData(trips, i, &prom_propinas, &prom_peaje, &prom_extra, &nA)==ADT_OK){
                    if(nA != 1){ //tengo que sacar este uno poruqe magic (mientras nA no sea cero copio)
                    str_or_num(propinas, MAX_LENGTH_AVG, prom_propinas);
                    str_or_num(peaje, MAX_LENGTH_AVG, prom_peaje);
                    str_or_num(extra, MAX_LENGTH_AVG, prom_extra);
                    fprintf(fileQ3,"%s;%d;%s;%s;%s\n", nombre_barrio, i, propinas, peaje, extra);
                    }
                }
            }
        }
        next_barrio(trips);
    }
    fclose(fileQ3);
    return OK;
}
/*
Rehacer esta funcion para cargar los porcentajes en el struct
del tad datos_de_pago y luego llamar a una funcion que ordene
el array_pagos por portentaje descendente y desempate por nombre
de metodo de pago.
*/
static VALERRCODES createQ4CSV(tripsADT trips, const char * file_name){
    FILE * fileQ4 = fopen(file_name, "w");
    if(fileQ4 == NULL){//checkeo que se haya abierto el archivo
        return COULD_NOT_OPEN;
    }
    //imprimo el encabezado
    fprintf(fileQ4, HEADERQ4);
    char payment_type[MAX_LENGTH_PAYMENT];
    double porcentaje;
    calcular_porcentajes(trips);
    for(int i=0; i<PAYMENT_COUNT;i++){
        if(getPagosData(trips, i,&porcentaje, payment_type)==ADT_OK){
            fprintf(fileQ4, "%s;%0.2f%%\n", payment_type, porcentaje);
        }
    }
    fclose(fileQ4);
    return OK;
}

VALERRCODES get_queries(tripsADT trips){
    VALERRCODES check;

    check = createQ1_Q2CSV(trips, FILE_NAME_Q1, FILE_NAME_Q2);    
    if(check != OK){
        return check;
    }
    check = createQ3CSV(trips, FILE_NAME_Q3);
    if(check != OK){
        return check;
    }
    check = createQ4CSV(trips, FILE_NAME_Q4);
    if(check != OK){
        return check;
    }
    return OK;
}
