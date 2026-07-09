#include "generatecsv.h"
#include <stdio.h>
    

/* Iteradores para Q1 - voy a tener que agregar las siguientes cosas al TAD para recorrer
    aquellos vectores sin dimension fija zonas iniciales, zonas finales, barrios:
    toBegin = empieza en la primera posicion
    hasNext = se fija si hay siguiente --> con lo que voy a recorrer vec
    current = para guardar el nombre del lugar en el que estoy ahora parado
    next = pasa al siguiente elemento
*/
//comienzo en la primera zona
void toBegin_zonaInicial(tripsADT trips){
    if(trips == NULL){
        return;
    }
    trips->currentZoneIdx = 0;
}
//me fijo si tiene sigueinte zona o si ya llegue al final
int hasNext_zonaInicial(tripsADT trips){
    if(trips == NULL){
        return;
    }
    return trips->currentZoneIdx < trips->zone_ammount;
}
//copio en name la zona en la que etoy parada
void current_zonaInicial(tripsADT trips, char * name){
    if(trips == NULL || trips->zone_ammount == 0 || trips->currentZoneIdx >= trips->zone_ammount) {
        return;
    }
    strcpy(name, trips->arr_zonas_inicio[trips->currentZoneIdx]->name);
}
//me voy a la proxima zona de incio
void next_zonaInicial(tripsADT trips){
    if (trips->currentZoneIdx < trips->zone_ammount){
       
    }
    trips->currentZoneIdx++;
}
//iteradores de la zona de fin
void toBegin_zonaFinal(tripsADT trips){
    if(trips == NULL || trips->zone_ammount == 0 || trips->arr_zonas_inicio == NULL) {
        return;
    }
    trips->arr_zonas_inicio[trips->currentZoneIdx]->current_ZonaFinalIdx = 0;
}

int hasNext_zonaFin(tripsADT trips){
    if(trips == NULL|| trips->zone_ammount == 0 || trips->arr_zonas_inicio == NULL) {
        return;
    }
    return trips->arr_zonas_inicio[trips->currentZoneIdx]->current_ZonaFinalIdx < trips->arr_zonas_inicio[trips->currentZoneIdx]->zona_fin_amount;
}
/*
   En esta funcion como ningun otra queary usa zonas finales del mismo modo que la 1, paso a la próxima 
   zona, pero antes guarda los datos 
*/
void next_zonaFin(tripsADT trips){
    if (trips == NULL || !hasNext_zonaFin(trips)){
        return;
    }
    trips->arr_zonas_inicio[trips->currentZoneIdx]->current_ZonaFinalIdx++;
}

ADTERRCODE getZonaFinData(tripsADT trips, char * name_zona_fin, int *total_trips){
    if(trips == NULL){
        return INVALID_AREA;
    }
    if(trips->arr_zonas_inicio != NULL){
        int idx_inicio = trips->currentZoneIdx;
        int idx_fin = trips->arr_zonas_inicio[trips->currentZoneIdx]->current_ZonaFinalIdx;
        strcpy(name_zona_fin, trips->arr_zonas_inicio[idx_inicio]->arr_zonas_fin[idx_fin]->name);
        *total_trips = trips->arr_zonas_inicio[idx_inicio]->arr_zonas_fin[idx_fin]->cant_viajes;
        return PASS;
    }
    return FAIL;
}

/* 
    Extraigo los datos de la zona de fin con la distancia mas larga, para extraerlos
    ya debo estar en la current zona inicial
   
*/

ADTERRCODE getLongestZonaFin(tripsADT trips, char * zona_fin, int *distance, fecha * date, hora * tiempo){
    //mientras se le haya cargado algun viaje reservo los valores
    if(trips->arr_zonas_inicio == NULL) {
        return INVALID_AREA ;
    }
    if(trips->zone_ammount == 0 ){
        return FAIL;
    }
    struct longest_zona_fin * zona_actual_longest = trips->arr_zonas_inicio[trips->currentZoneIdx]->longest_distance_trip;
    if(zona_actual_longest->longest_distance_trip != NULL){
        strcpy(zona_fin, zona_actual_longest->name);
        *distance = floor(zona_actual_longest->dist); //luego en el print redondeo a dos
        *date = zona_actual_longest->fecha_inicio;
        *tiempo = zona_actual_longest->hora_inicio;
        return PASS;
    }
    return FAIL;
}

void toBegin_barrio(tripsADT trips){
    if(trips == NULL){
        return;
    }
    trips->currentBarrioIdx = 0;
}
//me fijo si tiene sigueinte zona o si ya llegue al final
int hasNext_barrio(tripsADT trips){
    if(trips == NULL){
        return;
    }
    return trips->currentBarrioIdx < trips->barrio_ammount;
}
//copio en name la zona en la que etoy parada
void current_barrio(tripsADT trips, char * barrio_name){
    if (trips == NULL || trips->barrio_ammount == 0 || trips->barrio_arr == NULL){
        return;
    }
    strcpy(barrio_name, trips->barrio_arr[trips->currentBarrioIdx]->name);
}
//me voy a la proxima zona de incio
void next_barrio(tripsADT trips){
    if (trips == NULL|| !hasNext_barrio(trips)){
        return;
    }
    trips->currentBarrioIdx++;
}

/*
    Recorro la data dentro del vector de barrios
*/

ADTERRCODE getBarrioData(tripsADT trips, int hora, double * propinas, double *peajes, double *extra, int *nA){
    if(trips == NULL || trips->barrios_arr == NULL || trips->barrios_arr[trips->currentBarrioIdx]->datos_horas_arr == NULL) {
        return INVALID_AREA; 
    }
    struct datos_hora * hourData = trips->barrios_arr[trips->currentBarrioIdx]->datos_horas_arr[hora];
    if (hourData == NULL) {
        *nA = 1;
        *propinas = 0;
        *extra = 0;
        *peajes = 0;
        return PASS; 
    }
    double cant_prop = hourData->cant_viajes_propinas;
    double cant_extra = hourData->cant_viajes_cargos_extra;
    double cant_peajes = hourData->cant_viajes_peajes;
    if(cant_prop==0 && cant_extra==0 && cant_peajes==0){
        *nA = 1;
    }
    *propinas = (cant_prop>0) ? (floor(hourData->monto_total_propinas/cant_prop)) : 0;
    *extra = (cant_extra>0) ? (floor(hourData->monto_total_cargos_extra/cant_extra)):0;
    *peajes = (cant_peajes>0) ? (floor(hourData->monto_total_peajes/cant_peajes)):0;  
    return PASS;  
}

/*
    recorro el array de pagos y voy graurdando en los campos que le paso, claculo ademas el promedio aca y lo trunco
*/

ADTERRCODE getPagosData(tripsADT trips, int metodo, double * porcentaje, char * payment_type){
    if(trips->arr_pagos == NULL){
        return INVALID_AREA;
    }
    if(metodo < 0 || metodo >= PAYMENT_COUNT){
        return FAIL;
    }
    if (trips->arr_pagos == NULL || trips->arr_pagos[metodo] == NULL) {
        return INVALID_AREA; // no hay datos estructurados para ese método
    }
    double total = trips->arr_pagos[metodo]->total_viajes;
    double sameI_sameF = trips->arr_pagos[metodo]->cant_mismo_inicio_fin;
    double aux = (total != 0) ? floor((sameI_sameF/total)*100): 0;
    *porcentaje = aux;
    strcpy(payment_type,trips->arr_pagos[metodo]->name);
    return PASS;
}

/*
    Funciónes que van a crear el .csv 
   
*/
static VALERRCODES createQ1CSV(tripsADT trips, const char * file_name);
static VALERRCODES createQ2CSV(tripsADT trips, const char * file_name);
static VALERRCODES createQ3CSV(tripsADT trips, const char * file_name);
static VALERRCODES createQ4CSV(tripsADT trips, const char * file_name);


static VALERRCODES createQ1CSV(tripsADT trips, const char * file_name){
    if(file_name ==NULL){// checkeo que me hallan pasado un nombre válido de archivo
        return INVALID_NAME; //creo nuevo error?
    }
    FILE * fileQ1 = fopen(file_name, "w");
    if(fileQ1 == NULL){//checkeo que se haya abierto el archivo
        return COULD_NOT_OPEN;
    }
    //imprimo el encabezado
    fprintf(fileQ1, HEADERQ1);

    //creo variables donde voy a dejar todos los valores
    char zona_inicial[MAX_LENGTH_ZONE];
    char zona_final[MAX_LENGTH_ZONE];
    int cantidad_viajes;

//comienzo desde el principio del vectro de zonas iniciales 
    toBegin_zonaInicial(trips);
    while(hasNext_zonaInicial(trips)){

//guardo la current zona de inicio en la variable establecida
        current_zonaInicial(trips, zona_inicial);

//recorro el vector de zonas de fin de esa zona de inicio
        toBegin_zonaFinal(trips);
        while(hasNext_zonaFin(trips)){
            next_zonaFin(trips, zona_final, &cantidad_viajes);
            fprintf(fileQ1, "%s;%s;%d\n",zona_inicial, zona_final, cantidad_viajes);
        }
        next_zonaInicial(trips);
    }
    fclose(fileQ1);
    return OK;
}

static VALERRCODES createQ2CSV(tripsADT trips, const char * file_name){
    if(file_name ==NULL){// checkeo que me hallan pasado un nombre válido de archivo
        return INVALID_NAME; //creo nuevo error?
    }
    FILE * fileQ2 = fopen(file_name, "w");
    if(fileQ2 == NULL){//checkeo que se haya abierto el archivo
        return COULD_NOT_OPEN;
    }
    //imprimo el encabezado
    fprintf(fileQ2, HEADERQ2);
    char zona_inicial[MAX_LENGTH_ZONE];
    char zona_final[MAX_LENGTH_ZONE];
    int distancia;
    fecha date;
    hora tiempo;
    toBegin_zonaInicial(trips);
    while (hasNext_zonaInicial(trips)){
        current_zonaInicial(trips, zona_inicial);
        if(strcmp(zona_inicial,OUTSIDE_ZONE) != 0){
            if(getLongestZonaFin(trips,zona_final,&distancia, &date, &tiempo)==PASS){
                fprintf(fileQ2, "%s;%s;%d/%d/%d %d:%d:%d;%d\n", zona_inicial, zona_final, date.dia, date.mes, date.anio, tiempo.hora, tiempo.minutos, tiempo.segundos);
            }
        }
        next_zonaInicial(trips);        
    }
    fclose(fileQ2);
    return OK;    
}


static void str_or_num(char * guardo, double valor){
    (valor != 0 )  ? sprintf(guardo, "%0.2f", valor) :sprintf(guardo, "N/A");
}

static VALERRCODES createQ3CSV(tripsADT trips, const char * file_name){
    if(file_name ==NULL){// checkeo que me hallan pasado un nombre válido de archivo
        return INVALID_NAME; //creo nuevo error?
    }
    FILE * fileQ3 = fopen(file_name, "w");
    if(fileQ3 == NULL){//checkeo que se haya abierto el archivo
        return COULD_NOT_OPEN;
    }
    //imprimo el encabezado
    fprintf(fileQ3, HEADERQ3);
    char nombre_barrio[MAX_LENGTH_BOROUGH];
    double prom_propinas, prom_peaje, prom_extra;
    char propinas[MAX_SIZE_EXTRAS]; 
    char peaje[MAX_SIZE_EXTRAS];
    char extra[MAX_SIZE_EXTRAS];
    toBegin_barrio(trips);
    while(hasNext_barrio(trips)){
        current_barrio(trips,nombre_barrio);
        if(strcmp(nombre_barrio, OUTSIDE_BOROUGH) != 0){
            for(int i=0; i<HOURS;i++){
                int nA = 0;
                if(getBarrioData(trips, i, &prom_propinas, &prom_peaje, &prom_extra, &nA)==PASS){
                    if(nA != 1){ //tengo que sacar este uno poruqe magic (mientras nA no sea cero copio)
                    str_or_num(propinas, prom_propinas);
                    str_or_num(peaje,prom_peaje);
                    str_or_num(extra, prom_extra);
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

static VALERRCODES createQ4CSV(tripsADT trips, const char * file_name){
    if(file_name ==NULL){// checkeo que me hallan pasado un nombre válido de archivo
        return INVALID_NAME; //creo nuevo error?
    }
    FILE * fileQ4 = fopen(file_name, "w");
    if(fileQ4 == NULL){//checkeo que se haya abierto el archivo
        return COULD_NOT_OPEN;
    }
    //imprimo el encabezado
    fprintf(fileQ4, HEADERQ4);
    char payment_type[MAX_LENGTH_PAYMENT];
    double porcentaje;
    for(int i=0; i<PAYMENT_COUNT;i++){
        if(getPagosData(trips, i,&porcentaje, payment_type)==PASS){
            fprintf(fileQ4, "%s;%0.2f%%\n", payment_type, porcentaje);
        }
    }
    fclose(fileQ4);
    return OK;
}


VALERRCODES get_queries(tripsADT trips){
    if(trips == NULL){
        return NULL_ERROR;
    }
    VALERRCODES check;
    check = createQ1CSV(trips, FILE_NAME_Q1);
    if(check != OK){
        return check;
    }
    check = createQ2CSV(trips, FILE_NAME_Q2);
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