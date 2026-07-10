#include <stdlib.h>
#include <string.h>
#include "tripsadt.h"
#include "compare.h"
#include <stdbool.h>

typedef struct barrio * barrioPTR;

/* Constantes simbolicas utilizadas dentro del adt (desconocidas para el front) */
#define CDT_AMMOUNT 1
#define ZONE_BLOCK 10
#define BOROUGH_BLOCK 5
#define HOURS 24    
#define INVALID -1
#define INVALID_YEAR -1


typedef struct datos_de_pago {
    char * name; 
    int cant_mismo_inicio_fin;
    int total_viajes; //total de viajes con este medio de pago
    double porcentaje;
} datos_de_pago;


typedef struct datos_hora {
    // Acumuladores (Sumas) de montos totales
    double monto_total_propinas;      
    double monto_total_peajes;        
    double monto_total_cargos_extra;  

    // Cantidad de viajes donde hubo propinas, peajes, cargos extra
    unsigned long cant_viajes_propinas;     
	unsigned long cant_viajes_peajes;       
    unsigned long cant_viajes_cargos_extra; 
} datos_hora;


typedef struct barrio {
	char * name;
	datos_hora datos_horas_arr[HOURS]; //como es un vector de horas ( 0 a 23 ) deberia ser fijo, despues lo cambiamos    
} barrio;


typedef struct zona_fin {
	char * name;
    int cant_viajes;    // cantidad de viajes entre la zona de inicio y de fin
} zona_fin;


typedef struct longest_zona_fin{ 
	const char * name;

	//fecha y hora de inicio del viaje de zona_inicio a zona_fin
	fecha fecha_i;
	hora hora_i;

    size_t duration_minutes;
    double dist; //distancia en millas del viaje
} longest_zona_fin;


typedef struct zona_inicio {
	char * name;
    int id;

	barrioPTR barrio_inicio; //puntero al barrio al que pertenece la zona de inicio
    longest_zona_fin * longest_distance_trip; //puntero al viaje con mayor distancia en millas
	zona_fin **arr_zonas_fin; 

    size_t zona_fin_ammount;
    size_t zona_fin_capacity;
    size_t current_ZonaFinalIdx;

} zona_inicio;


typedef struct tripsCDT{
    zona_inicio **arr_zonas_inicio;
    barrio **barrio_arr;

    size_t zone_capacity;
    size_t zone_ammount;

    size_t barrio_capacity;
    size_t barrio_ammount;

    size_t currentZoneIdx;
    size_t currentBarrioIdx;

    signed long from_year;
    signed long to_year;

    int outside_zone_id;

    //array de punteros a struct datos de pago
    datos_de_pago ** arr_pagos;
    size_t payment_count;

} tripsCDT;

/*
    Realiza una busqueda binaria generica sobre un arreglo de punteros ordenado.
    arr: arreglo de punteros ordenado segun el criterio de cmp.
    ammount: cantidad de elementos del arreglo.
    target: puntero a la clave a buscar (su tipo lo interpreta cmp).
    cmp: funcion de comparacion entre un elemento del arreglo y el target.
    found: se setea en true si el elemento existe, false en caso contrario.
    Retorna el indice del elemento si existe, o el indice donde deberia
    insertarse para mantener el orden si no existe.
*/
static size_t binarySearch(void ** arr, size_t ammount, const void * target, int (*cmp)(const void *, const void *), bool * found);

/*
    Agranda un bloque de memoria si la cantidad de elementos alcanzo la capacidad.
    array: puntero al arreglo a agrandar.
    capacity: puntero a la capacidad actual; se actualiza si se agranda.
    ammount: cantidad de elementos ocupados en el arreglo.
    blockSize: cantidad de elementos que se agregan al agrandar.
    elemSize: cantidad de bytes que ocupa cada elemento.
    Retorna ADT_OK si no hizo falta agrandar o si se agrando con exito,
    y ADT_ERR_MEM si fallo la reserva de memoria.
*/
static ADTERRCODE growArray(void ** array, size_t * capacity, size_t ammount, size_t blockSize, size_t elemSize);

/*
    Busca un barrio por nombre en el arreglo de barrios (ordenado alfabeticamente).
    Si el barrio ya existe retorna su puntero; si no existe lo crea, lo inserta
    manteniendo el orden e inicializa en cero sus datos por hora.
    tripsadt: el tad.
    borough_name: nombre del barrio a buscar o agregar.
    Retorna el puntero al barrio, o NULL si fallo la reserva de memoria.
*/
static barrioPTR addBorough(tripsADT tripsadt, char * borough_name);

/*
    Inserta una nueva zona de fin en el arreglo de zonas de fin de una zona de inicio,
    en la posicion indicada para mantener el orden alfabetico, e inicializa su primer viaje.
    zona_i_ptr: zona de inicio en cuyo arreglo se inserta la zona de fin.
    zona_fin_name: nombre de la zona de fin (se guarda como puntero compartido, no se copia).
    insert_idx: posicion del arreglo donde se realiza la insercion.
    Retorna ADT_ERR_MEM si fallo la reserva de memoria y ADT_OK si todo salio bien.
*/
static ADTERRCODE insertZonaFin(zona_inicio * zona_i_ptr, char * zona_fin_name, size_t insert_idx);

/*
    Carga en dest los datos del viaje mas largo de una zona de inicio.
    dest: estructura donde se copian los datos.
    name: nombre de la zona de fin del viaje.
    f: fecha de inicio del viaje.
    h: hora de inicio del viaje.
    duration: duracion del viaje en minutos.
    dist: distancia del viaje en millas.
*/
static void cargarDatosLongest(longest_zona_fin * dest, const char * name, const fecha * f, const hora * h, size_t duration, double dist);

/*
    Compara dos momentos (fecha y hora) cronologicamente.
    f1, h1: fecha y hora del primer momento.
    f2, h2: fecha y hora del segundo momento.
    Retorna un valor mayor a 0 si el primer momento es mas reciente que el segundo,
    menor a 0 si es mas antiguo, y 0 si son iguales.
*/
static int compararCronologia(const fecha * f1, const hora * h1, const fecha * f2, const hora * h2);

/*
    Busca el indice de un medio de pago dentro del arreglo de pagos.
    tripsadt: el tad.
    payment_type: nombre del medio de pago a buscar.
    Retorna el indice del medio de pago, o INVALID si no se reconoce.
*/
static int getPaymentIndex(const tripsADT tripsadt, const char * payment_type);

/*
    Indica si un anio esta dentro del rango de años configurado para filtrar.
    Un limite negativo se interpreta como "sin filtro" en ese extremo del rango.
    tripsadt: el tad.
    trip_year: anio de inicio del viaje a evaluar.
    Retorna true si el viaje debe considerarse y false en caso contrario.
*/
static bool IsYearInFilterRange(const tripsADT tripsadt, size_t trip_year);

/*
    Libera el arreglo de zonas de inicio con todos sus datos asociados
    (nombre, viaje mas largo y arreglo de zonas de fin) y tambien los barrios.
    Recibe el tad.
*/
static void freeZone(tripsADT tripsadt);

/*
    Libera el arreglo de barrios y todos los barrios que contiene.
    Recibe el tad.
*/
static void freeBorough(tripsADT tripsadt);

/* Ordenamientos (qsort) */

/*
    Compara dos zonas de inicio por su id, para ordenarlas en forma ascendente.
    a, b: punteros a los dos elementos del arreglo que se estan comparando.
    Retorna un valor menor a 0 si la primera zona tiene menor id, mayor a 0 si
    tiene mayor id, y 0 si ambas tienen el mismo id.
*/
static int cmpZonaInicioIDQsort(const void * a, const void * b);

/*
    Compara dos zonas de inicio por su nombre, para ordenarlas alfabeticamente
    en forma ascendente.
    a, b: punteros a los dos elementos del arreglo que se estan comparando.
    Retorna un valor menor a 0, 0 o mayor a 0 segun el orden alfabetico de los
    nombres (resultado de strcmp).
*/
static int cmpZonaInicioNombreQsort(const void * a, const void * b);

/*
    Compara el id de una zona con un id buscado.
    elemento: puntero a la zona del arreglo.
    targetPtr: puntero al id (int) que se esta buscando.
    Retorna un valor menor a 0 si el id de la zona es menor al buscado, mayor a 0
    si es mayor, y 0 si son iguales.
*/
int cmpZonaIDBsearch(const void * elemento, const void * targetPtr);

/*
    Compara el nombre de una zona de fin con un nombre buscado.
    elemento: puntero a la zona de fin del arreglo.
    targetPtr: puntero al nombre (string) que se esta buscando.
    Retorna un valor menor a 0, 0 o mayor a 0 segun el orden alfabetico entre el
    nombre de la zona de fin y el buscado (resultado de strcmp).
*/
int cmpZonaFinNombreBsearch(const void * elemento, const void * targetPtr);

/*
    Compara el nombre de un barrio con un nombre buscado.
    elemento: puntero al barrio del arreglo.
    targetPtr: puntero al nombre (string) que se esta buscando.
    Retorna un valor menor a 0, 0 o mayor a 0 segun el orden alfabetico entre el
    nombre del barrio y el buscado (resultado de strcmp).
*/
static int cmpBarrioNombreBsearch(const void * elemento, const void * targetPtr);

/*
    Compara dos medios de pago para ordenarlos en forma descendente por
    porcentaje, y a igual porcentaje en forma ascendente alfabetica por nombre.
    a, b: punteros a los dos elementos del arreglo que se estan comparando.
    Retorna un valor menor a 0 si el primer medio de pago debe ir antes, mayor a 0
    si debe ir despues, y 0 si son equivalentes en ambos criterios.
*/
static int compare_pagos(const void * a, const void * b);

static bool IsYearInFilterRange(const tripsADT tripsadt, size_t trip_year) {
    long from = tripsadt->from_year;
    long to = tripsadt->to_year;

    // Caso 1: Ambos son negativos -> Se consideran todos los viajes (sin filtro)
    if (from < 0 && to < 0) {
        return true;
    }

    // Caso 2: to_year es negativo pero from_year es positivo -> Desde 'from' en adelante
    if (from >= 0 && to < 0) {
        return trip_year >= (size_t)from;
    }

    // Caso 3: Ambos son positivos -> Rango cerrado [from, to] inclusive
    if (from >= 0 && to >= 0) {
        return (trip_year >= (size_t)from && trip_year <= (size_t)to);
    }

    // Por seguridad defensiva, si cae en un caso no contemplado (ej: from < 0 y to >= 0)
    return false; 
}


void calcular_porcentajes(tripsADT tripsadt){
    for(size_t i = 0; i < tripsadt->payment_count; i++){
        if (tripsadt->arr_pagos[i]->total_viajes > 0) {
            tripsadt->arr_pagos[i]->porcentaje = (double)tripsadt->arr_pagos[i]->cant_mismo_inicio_fin / tripsadt->arr_pagos[i]->total_viajes;
        } else {
            tripsadt->arr_pagos[i]->porcentaje = 0.0;
        }
    }
    qsort(tripsadt->arr_pagos, tripsadt->payment_count, sizeof(*tripsadt->arr_pagos), compare_pagos);
}

static int getPaymentIndex(const tripsADT tripsadt, const char * payment_type) {
    for (size_t i = 0; i < tripsadt->payment_count; i++) {
        if (strcmp(tripsadt->arr_pagos[i]->name, payment_type) == 0) {
            return (int)i;
        }
    }
    return INVALID; // valor no reconocido
}

/*
    Realiza una búsqueda binaria genérica en un arreglo de punteros.
    Si no encuentra el elemento, devuelve el índice exacto donde debería insertarse.
    @param arr Arreglo genérico de punteros (void **).
    @param ammount Cantidad actual de elementos en el arreglo.
    @param target String (nombre) a buscar.
    @param cmp Puntero a la función de comparación (el criterio).
    @param found Puntero a bool que será 'true' si existe, o 'false' si no.
    @return int El índice del elemento, o el índice de inserción si no existe.
 */
static size_t binarySearch(void ** arr, size_t ammount, const void * target, int (*cmp)(const void *, const void *), bool * found){    // Paso 1: Manejo de arreglo vacío
    if (ammount == 0) {
        *found = false;
        return 0;
    }

    // Paso 2: Declaración de límites con tipos con signo (long)
    int low = 0;
    int high =  ammount - 1;
    int mid;
    int cmpResult;

    // Se asume inicialmente que no se encuentra
    *found = false;

    // Paso 3: Bucle de partición
    while (low <= high) {
        // Cálculo del punto medio
        mid = low + (high - low) / 2;
        
        // Paso 4: Delegación de la comparación
        cmpResult = cmp(arr[mid], target);

        // Paso 5: Evaluación de resultados
        if (cmpResult == 0) {
            *found = true;
            return mid; //encuentra el resultado
        } else if (cmpResult < 0) {
            // El elemento en 'mid' es menor al target. Buscar a la derecha.
            low = mid + 1;
        } else {
            // El elemento en 'mid' es mayor al target. Buscar a la izquierda.
            high = mid - 1;
        }
    }
    
    // Paso 6: Retorno del índice de inserción
    return (size_t)low;
}
static ADTERRCODE growArray(void ** array, size_t * capacity, size_t ammount, size_t blockSize, size_t elemSize) {
    // Solo agrandamos si no hay más espacio
    if (ammount < *capacity) {
        return ADT_OK;
    }

    size_t newCap = *capacity + blockSize;
    // Usamos realloc y un puntero auxiliar para validar
    void * aux = realloc(*array, newCap * elemSize);
    
    if (aux == NULL) {
        return ADT_ERR_MEM;
    }

    // Actualizamos el puntero original y la capacidad
    *array = aux;
    *capacity = newCap;
    return ADT_OK;
}
void setOutsideZoneId(tripsADT adt, int id){
    if(adt != NULL) adt->outside_zone_id = id;
}

tripsADT newtripsADT(signed long from_year, signed long to_year, char ** payment_types, size_t payment_count){

    tripsADT new_adt = calloc(CDT_AMMOUNT, sizeof(tripsCDT));
    if (new_adt == NULL) {
        return NULL;
    }
    new_adt->from_year = from_year;
    new_adt->to_year = to_year;
    new_adt->outside_zone_id = INVALID;
    new_adt->payment_count = payment_count;

    // Reservamos el arreglo de punteros a datos_de_pago
    new_adt->arr_pagos = malloc(payment_count * sizeof(datos_de_pago *));
    if (new_adt->arr_pagos == NULL) {
        free(new_adt);
        return NULL;
    }

    for (size_t i = 0; i < payment_count; i++) {
        new_adt->arr_pagos[i] = malloc(sizeof(datos_de_pago));
        if (new_adt->arr_pagos[i] == NULL) {
            for (size_t j = 0; j < i; j++) {
                free(new_adt->arr_pagos[j]->name);
                free(new_adt->arr_pagos[j]);
            }
            free(new_adt->arr_pagos);
            free(new_adt);
            return NULL;
        }

        // Copia propia del nombre: el back no depende de la memoria del front
        new_adt->arr_pagos[i]->name = strdup(payment_types[i]);
        if (new_adt->arr_pagos[i]->name == NULL) {
            free(new_adt->arr_pagos[i]);
            for (size_t j = 0; j < i; j++) {
                free(new_adt->arr_pagos[j]->name);
                free(new_adt->arr_pagos[j]);
            }
            free(new_adt->arr_pagos);
            free(new_adt);
            return NULL;
        }

        new_adt->arr_pagos[i]->cant_mismo_inicio_fin = 0;
        new_adt->arr_pagos[i]->total_viajes = 0;
        new_adt->arr_pagos[i]->porcentaje = 0.0;
    }

    return new_adt;
}
ADTERRCODE addZone(tripsADT tripsadt, int id, char * zone_name, char * b_inicio){

    zona_inicio * new_zona = malloc(sizeof(zona_inicio));
    if (new_zona == NULL) {
        return ADT_ERR_MEM;
    }
    new_zona->id = id;

    new_zona->name = strdup(zone_name);
    if (new_zona->name == NULL) {
        free(new_zona);
        return ADT_ERR_MEM;
    }
    new_zona->barrio_inicio = addBorough(tripsadt, b_inicio);
    if(new_zona->barrio_inicio == NULL){
        return ADT_ERR_MEM;
    }
    new_zona->longest_distance_trip = NULL;
    new_zona->arr_zonas_fin = NULL;
    new_zona->zona_fin_ammount = 0;
    new_zona->zona_fin_capacity = 0;

    //verificar si hay espacio en tripsadt->arr_zonas_inicio
    ADTERRCODE err = growArray((void**)&(tripsadt->arr_zonas_inicio), &tripsadt->zone_capacity, tripsadt->zone_ammount, ZONE_BLOCK, sizeof(*tripsadt->arr_zonas_inicio));   
    if (err != ADT_OK){
        free(new_zona->name);
        free(new_zona);
        return err;
    }
    //una vez ya agrandado el vector, agreo new_zona.
    tripsadt->arr_zonas_inicio[tripsadt->zone_ammount] = new_zona;
    tripsadt->zone_ammount++;

    return ADT_OK;
}
static barrioPTR addBorough(tripsADT tripsadt, char * borough_name){

    bool found;
    size_t insert_idx = binarySearch((void **)tripsadt->barrio_arr, tripsadt->barrio_ammount, borough_name, cmpBarrioNombreBsearch, &found);

    // Si ya existe, se retorna directamente el puntero sin hacer malloc
    if (found == true) {
        return tripsadt->barrio_arr[insert_idx];
    }

    // Si no existe, PRIMERO se verifica el espacio y se agranda el vector si es necesario
    ADTERRCODE err = growArray((void**)&(tripsadt->barrio_arr), &tripsadt->barrio_capacity, tripsadt->barrio_ammount, BOROUGH_BLOCK, sizeof(*tripsadt->barrio_arr));   
    if (err != ADT_OK) {
        return NULL;
    }

    // SEGUNDO: Se reserva la memoria para el nuevo barrio
    barrioPTR new_barrio = malloc(sizeof(barrio));
    if (new_barrio == NULL) {
        return NULL;
    }

    new_barrio->name = strdup(borough_name);
    if (new_barrio->name == NULL) {
        free(new_barrio);
        return NULL;
    }

    // Inicialización en 0 de todos los struct horas
    for(int i = 0; i < HOURS; i++){
        new_barrio->datos_horas_arr[i].monto_total_propinas = 0;
        new_barrio->datos_horas_arr[i].monto_total_peajes = 0;
        new_barrio->datos_horas_arr[i].monto_total_cargos_extra = 0;
        new_barrio->datos_horas_arr[i].cant_viajes_propinas = 0;
        new_barrio->datos_horas_arr[i].cant_viajes_peajes = 0;
        new_barrio->datos_horas_arr[i].cant_viajes_cargos_extra = 0;
    }

    // TERCERO: Se desplazan los elementos hacia la derecha para hacer el hueco
    // Solo se mueve si el índice de inserción no es exactamente el final del vector
    size_t elementos_a_mover = tripsadt->barrio_ammount - insert_idx;
    
    if (elementos_a_mover > 0) {  
        //tranquila lore ya me fije que memmove sea de la liberia estandar de C
        memmove(&(tripsadt->barrio_arr[insert_idx + 1]), 
                &(tripsadt->barrio_arr[insert_idx]), 
                elementos_a_mover * sizeof(barrioPTR));
    }

    // CUARTO: Se inserta el nuevo barrio y se incrementa la cantidad
    tripsadt->barrio_arr[insert_idx] = new_barrio;
    tripsadt->barrio_ammount++;

    return new_barrio;
}
static ADTERRCODE insertZonaFin(zona_inicio * zona_i_ptr, char * zona_fin_name, size_t insert_idx){

    //1)verifico si hay espacio en el vector de zonas de fin, sino, lo agranda
    ADTERRCODE err = growArray((void**)&(zona_i_ptr->arr_zonas_fin), &(zona_i_ptr->zona_fin_capacity), zona_i_ptr->zona_fin_ammount, ZONE_BLOCK, sizeof(*zona_i_ptr->arr_zonas_fin));
    if( err != ADT_OK){
        return err;
    }

    //ahora que hay espacio, muevo a la derecha todos los punteros a zona_fin del vector zoan_i_ptr
    // Solo se mueve si el índice de inserción no es exactamente el final del vector
    size_t elementos_a_mover = zona_i_ptr->zona_fin_ammount - insert_idx;
    
    if (elementos_a_mover > 0) {  
        //tranquila lore ya me fije que memmove sea de la liberia estandar de C
        memmove(&(zona_i_ptr->arr_zonas_fin[insert_idx + 1]), 
                &(zona_i_ptr->arr_zonas_fin[insert_idx]), 
                elementos_a_mover * sizeof(*zona_i_ptr->arr_zonas_fin));
    }

    //creo la zona y la inserto
    zona_fin * new_zona_fin = malloc(sizeof(zona_fin));
    if (new_zona_fin == NULL) {
        return ADT_ERR_MEM;
    }

    //Copia del nombre y reseteo de contadores (Query 1 y 2)
    new_zona_fin->name = zona_fin_name;
    new_zona_fin->cant_viajes = 1; // Primer viaje registrado
    
    //Insertar en el hueco y actualizar contador
    zona_i_ptr->arr_zonas_fin[insert_idx] = new_zona_fin;
    zona_i_ptr->zona_fin_ammount++;

    return ADT_OK;

}

static void cargarDatosLongest(longest_zona_fin * dest, const char * name, const fecha * f, const hora * h, size_t duration, double dist) {    dest->name = name;
    dest->fecha_i = *f;  // Copia directa de toda la struct fecha
    dest->hora_i = *h;    // Copia directa de toda la struct hora
    dest->duration_minutes = duration;
    dest->dist = dist;
}

// Compara dos momentos cronológicamente. Retorna > 0 si el primero es más RECIENTE que el segundo.
static int compararCronologia(const fecha * f1, const hora * h1, const fecha * f2, const hora * h2) {
    if (f1->anio != f2->anio){
        return f1->anio - f2->anio;
    } 
    if (f1->mes != f2->mes) {
        return f1->mes - f2->mes;
    }  
    if (f1->dia != f2->dia){
        return f1->dia - f2->dia;
    }
    if (h1->hora != h2->hora){
        return h1->hora - h2->hora;
    } 
    if (h1->minutos != h2->minutos) {
        return h1->minutos - h2->minutos;
    }
    return h1->segundos - h2->segundos;
}

ADTERRCODE registerTripData(
    tripsADT tripsadt, 
    fecha * fecha_inicio, 
    hora * hora_inicio, 
    size_t duration_minutes, 
    double trip_dist, 
    int zona_i, 
    int zona_f, 
    char * payment_type, 
    bool has_tips, 
    bool has_tolls, 
    bool has_extra_charges,
    double total_amount
){
    static int sorted = 0;
    if(sorted == 0){
        sorted = 1;
        //ordeno vector de zonas en base al id
        qsort(tripsadt->arr_zonas_inicio, tripsadt->zone_ammount, sizeof(*tripsadt->arr_zonas_inicio), cmpZonaInicioIDQsort);
    }

    //no guardo ningun dato
    bool found_zonaI = false;
    size_t idx_zonaI = binarySearch((void**)tripsadt->arr_zonas_inicio, tripsadt->zone_ammount, &zona_i, cmpZonaIDBsearch, &found_zonaI);

    bool found_zonaF = false;
    size_t idx_zonaF = binarySearch((void**)tripsadt->arr_zonas_inicio, tripsadt->zone_ammount, &zona_f, cmpZonaIDBsearch, &found_zonaF);
    if(found_zonaI && found_zonaF){
        // si ambas zonas son validas, puedo continuar la ejecucion
        //como encontre la zona de fin en el vector de zonas de inicio, me guardo su nombre como target para el bsearch
        char * aux_name = tripsadt->arr_zonas_inicio[idx_zonaF]->name;

        bool found = false;
        //busco si la zona de fin ya fue agregada en el array de zonas de fin
        int idx = binarySearch((void**)tripsadt->arr_zonas_inicio[idx_zonaI]->arr_zonas_fin, tripsadt->arr_zonas_inicio[idx_zonaI]->zona_fin_ammount, aux_name, cmpZonaFinNombreBsearch, &found);
        if(found){
            //si la encontro solo actualizo los datos
            tripsadt->arr_zonas_inicio[idx_zonaI]->arr_zonas_fin[idx]->cant_viajes++;
        }
        else{
            //llamo una funcion para insertar la zona de fin en idx
            ADTERRCODE err = insertZonaFin(tripsadt->arr_zonas_inicio[idx_zonaI], aux_name, idx);
            if(err != ADT_OK){
                return err;
            }
        }

        //cree punteros auxiliares para mas comodidad
        zona_inicio * aux_zonaI = tripsadt->arr_zonas_inicio[idx_zonaI];
        longest_zona_fin * aux_longest = aux_zonaI->longest_distance_trip;

        if (zona_i != tripsadt->outside_zone_id && zona_f != tripsadt->outside_zone_id){
            if (aux_longest == NULL) {
                // Es el primer viaje: creamos la estructura
                aux_longest = malloc(sizeof(*aux_longest));
                if (aux_longest == NULL){
                    return ADT_ERR_MEM;
                }
                aux_zonaI->longest_distance_trip = aux_longest;
                
                // Le asignamos directamente los datos del viaje actual (incluyendo trip_dist)
                cargarDatosLongest(aux_longest, aux_name, fecha_inicio, hora_inicio, duration_minutes, trip_dist);
            } 
            else {
                // Ya existía un viaje: comparamos distancias
                if (trip_dist > aux_longest->dist) {
                    cargarDatosLongest(aux_longest, aux_name, fecha_inicio, hora_inicio, duration_minutes, trip_dist);
                } 
                else if (trip_dist == aux_longest->dist) {
                    //Misma distancia, desempatamos optando por el más RECIENTE (> 0)
                    if (compararCronologia(fecha_inicio, hora_inicio, &aux_longest->fecha_i, &aux_longest->hora_i) > 0) {
                        cargarDatosLongest(aux_longest, aux_name, fecha_inicio, hora_inicio, duration_minutes, trip_dist);
                    }
                }
            }
        }

        barrioPTR aux_barrio_ptr = aux_zonaI->barrio_inicio;
        //indexo el vector de horas del barrio con hora_inicio->hora y actualizo 
        //los datos.
        if(has_tips){
            aux_barrio_ptr->datos_horas_arr[hora_inicio->hora].monto_total_propinas += total_amount;
            aux_barrio_ptr->datos_horas_arr[hora_inicio->hora].cant_viajes_propinas++;
        }
        if(has_tolls){
            aux_barrio_ptr->datos_horas_arr[hora_inicio->hora].monto_total_peajes += total_amount;
            aux_barrio_ptr->datos_horas_arr[hora_inicio->hora].cant_viajes_peajes++;
        }
        if(has_extra_charges){
            aux_barrio_ptr->datos_horas_arr[hora_inicio->hora].monto_total_cargos_extra += total_amount;
            aux_barrio_ptr->datos_horas_arr[hora_inicio->hora].cant_viajes_cargos_extra++;
        }

        if (IsYearInFilterRange(tripsadt, fecha_inicio->anio)) {

            int pay_idx = getPaymentIndex(tripsadt, payment_type);

            if (pay_idx != INVALID) {
                tripsadt->arr_pagos[pay_idx]->total_viajes++;

                if (strcmp(aux_zonaI->name, aux_name) == 0) {
                    tripsadt->arr_pagos[pay_idx]->cant_mismo_inicio_fin++;
                }
            }
        }
    }
    return ADT_OK;
}

void toBegin_zonaInicial(tripsADT tripsadt){
    if(tripsadt == NULL){
        return;
    }
    static int sorted_name = 0;
    if(sorted_name == 0){
        sorted_name = 1;
        //ordeno vector de zonas en base al id
        qsort(tripsadt->arr_zonas_inicio, tripsadt->zone_ammount, sizeof(*tripsadt->arr_zonas_inicio),  cmpZonaInicioNombreQsort);
    }
    tripsadt->currentZoneIdx = 0;
}

int hasNext_zonaInicial(tripsADT trips){
    if(trips == NULL){
        return false;
    }
    return trips->currentZoneIdx < trips->zone_ammount;
}   

//copio en name la zona en la que etoy parada
void current_zonaInicial(tripsADT trips, char * name_q1){
    if(trips == NULL || trips->zone_ammount == 0 ) {
        return;
    }
    strcpy(name_q1, trips->arr_zonas_inicio[trips->currentZoneIdx]->name);
}

//me voy a la proxima zona de incio
void next_zonaInicial(tripsADT trips){
    if(trips == NULL){
	return;
    }
    if (trips->currentZoneIdx < trips->zone_ammount){
      	trips->currentZoneIdx++;
    }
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
        return 0;
    }
    return trips->arr_zonas_inicio[trips->currentZoneIdx]->current_ZonaFinalIdx < trips->arr_zonas_inicio[trips->currentZoneIdx]->zona_fin_ammount;
}

void next_zonaFin(tripsADT trips){
    if (trips == NULL || !hasNext_zonaFin(trips)){
        return;
    }
    trips->arr_zonas_inicio[trips->currentZoneIdx]->current_ZonaFinalIdx++;
}

ADTERRCODE getZonaFinData(tripsADT trips, char * name_zona_fin, int *total_trips){
    if(trips == NULL){
        return ADT_ERR_NO_ADT;
    }
    if(trips->arr_zonas_inicio != NULL){
        int idx_inicio = trips->currentZoneIdx;
        int idx_fin = trips->arr_zonas_inicio[trips->currentZoneIdx]->current_ZonaFinalIdx;
        strcpy(name_zona_fin, trips->arr_zonas_inicio[idx_inicio]->arr_zonas_fin[idx_fin]->name);
        *total_trips = trips->arr_zonas_inicio[idx_inicio]->arr_zonas_fin[idx_fin]->cant_viajes;
        return ADT_OK;
    }
    return ADT_ERR_NO_ZONES;
}

ADTERRCODE getLongestZonaFin(tripsADT trips, char * name, int *distance, fecha * date, hora * tiempo){
    //mientras se le haya cargado algun viaje reservo los valores
    if(trips == NULL) {
        return ADT_ERR_NO_ADT;
    }

    if(trips->arr_zonas_inicio == NULL) {
        return ADT_ERR_NO_ZONES;
    }

    struct longest_zona_fin * zona_actual_longest = trips->arr_zonas_inicio[trips->currentZoneIdx]->longest_distance_trip;
    if (zona_actual_longest == NULL) {
        return ADT_ERR_NO_LONGEST;   // o un código nuevo tipo ADT_NO_LONGEST
    }
    *distance = (int)(zona_actual_longest->dist * 100);
    *date = zona_actual_longest->fecha_i;
    *tiempo = zona_actual_longest->hora_i;
    strcpy(name, zona_actual_longest->name);
    return ADT_OK;

}

void toBegin_barrio(tripsADT trips){
    if(trips == NULL){
        return;
    }
    trips->currentBarrioIdx = 0;
}

bool hasNext_barrio(tripsADT trips){
    if(trips == NULL){
        return false;
    }
    return trips->currentBarrioIdx < trips->barrio_ammount;
}

ADTERRCODE current_barrio(tripsADT trips, char * barrio_name){
    if (trips == NULL || trips->barrio_ammount == 0 || trips->barrio_arr == NULL){
        return ADT_ERR_NO_BOROUGH;
    }
    strcpy(barrio_name, trips->barrio_arr[trips->currentBarrioIdx]->name);
    return ADT_OK;
}

void next_barrio(tripsADT trips){
    if (hasNext_barrio(trips) == ADT_ERR_NO_BOROUGH){
        return;
    }
    trips->currentBarrioIdx++;
}
ADTERRCODE getBarrioData(tripsADT trips, int hora, long int * propinas, long int *peajes, long int *extra, int *nA){
    if(trips == NULL || trips->barrio_arr == NULL ) {
        return ADT_ERR_NO_BOROUGH; 
    }
    struct datos_hora * hourData = &(trips->barrio_arr[trips->currentBarrioIdx]->datos_horas_arr[hora]);
    if (hourData == NULL) {
        *nA = 1;
        *propinas = 0;
        *extra = 0;
        *peajes = 0;
        return ADT_OK; 
    }
    double cant_prop = hourData->cant_viajes_propinas;
    double cant_extra = hourData->cant_viajes_cargos_extra;
    double cant_peajes = hourData->cant_viajes_peajes;
    if(cant_prop==0 && cant_extra==0 && cant_peajes==0){
        *nA = 1;
    }
    *propinas = (cant_prop>0)   ? (long)((hourData->monto_total_propinas   / cant_prop)   * 100) : 0;
    *extra    = (cant_extra>0)  ? (long)((hourData->monto_total_cargos_extra/ cant_extra) * 100) : 0;
    *peajes   = (cant_peajes>0) ? (long)((hourData->monto_total_peajes     / cant_peajes) * 100) : 0;
    return ADT_OK;  
}

ADTERRCODE getPagosData(tripsADT trips, int metodo, long int * porcentaje, char * payment_type){

    if(metodo < 0 || (size_t)metodo >= trips->payment_count){
        return ADT_PAGOS_OUT_OF_IDX;
    }
    if (trips->arr_pagos[metodo] == NULL) {
        return ADT_ERR_NO_PAY;
    }
    *porcentaje = (long int)(trips->arr_pagos[metodo]->porcentaje * 10000);
    strcpy(payment_type, trips->arr_pagos[metodo]->name);
    return ADT_OK;
}

static int cmpZonaInicioIDQsort(const void * a, const void * b) {
    /* Recordatorio: qsort pasa la dirección de la "cajita" (puntero a puntero).
    */
    const zona_inicio * const * ptrA = (const zona_inicio * const *)a;
    const zona_inicio * const * ptrB = (const zona_inicio * const *)b;
    
    // Comparación segura para enteros
    if ((*ptrA)->id < (*ptrB)->id) {
        return -1;
    } else if ((*ptrA)->id > (*ptrB)->id) {
        return 1;
    }
    return 0;
}

static int cmpZonaInicioNombreQsort(const void * a, const void * b) {
    const zona_inicio * const * ptrA = (const zona_inicio * const *)a;
    const zona_inicio * const * ptrB = (const zona_inicio * const *)b;
    return strcmp((*ptrA)->name, (*ptrB)->name);
}

static int cmpZonaIDBsearch(const void * elemento, const void * targetPtr) {
    const zona_inicio * zi = (const zona_inicio *)elemento;
    const int * targetID = (const int *)targetPtr; // Casteo correcto a int*

    if (zi->id < *targetID) {
        return -1;
    } else if (zi->id > *targetID) {
        return 1;
    }
    return 0;
}

static int cmpZonaFinNombreBsearch(const void * elemento, const void * targetNamePtr) {
    const zona_fin * zf = (const zona_fin *)elemento;
    const char * targetName = (const char *)targetNamePtr;
    return strcmp(zf->name, targetName);
}

static int cmpBarrioNombreBsearch(const void * elemento, const void * targetNamePtr) {
    const barrio * b = (const barrio *)elemento; 
    const char * targetName = (const char *)targetNamePtr; // Casteo adentro
    return strcmp(b->name, targetName);
}
static int compare_pagos(const void * a, const void * b){

    const datos_de_pago * pago_a = *(const datos_de_pago **)a;
    const datos_de_pago * pago_b = *(const datos_de_pago **)b;

    // Comparación por porcentaje descendente (de mayor a menor)
    if (pago_a->porcentaje > pago_b->porcentaje) {
        return -1; 
    }
    if (pago_a->porcentaje < pago_b->porcentaje) {
        return 1;
    }

    // Desempate alfabético ascendente (A-Z) en caso de igual porcentaje
    return strcmp(pago_a->name, pago_b->name);
}

static void freeZonaFin(zona_inicio * zonaInicio) {
    if (zonaInicio->arr_zonas_fin == NULL) return;
    for (size_t i = 0; i < zonaInicio->zona_fin_ammount; i++) {
       // NO liberar ->name porque es un puntero compartido
       free(zonaInicio->arr_zonas_fin[i]); // Solo liberás el struct zona_fin
    }
    free(zonaInicio->arr_zonas_fin);
}

static void freeZone(tripsADT tripsadt) {
    for (size_t i = 0; i < tripsadt->zone_ammount; i++) {
        free(tripsadt->arr_zonas_inicio[i]->name);

        if (tripsadt->arr_zonas_inicio[i]->longest_distance_trip != NULL) {
            // ->name is a borrowed pointer (shared with some zone's ->name),
            // so only free the struct itself, not the name.
            free(tripsadt->arr_zonas_inicio[i]->longest_distance_trip);
        }

        freeZonaFin(tripsadt->arr_zonas_inicio[i]);
        free(tripsadt->arr_zonas_inicio[i]);
    }
    free(tripsadt->arr_zonas_inicio);
    freeBorough(tripsadt);
}

static void freeBorough(tripsADT tripsadt){

    for(size_t i = 0; i < tripsadt->barrio_ammount; i++){
        free(tripsadt->barrio_arr[i]->name);
        free(tripsadt->barrio_arr[i]);
    }
    free(tripsadt->barrio_arr);
}

void freeTripsADT(tripsADT tripsadt){
    if (tripsadt == NULL) return;

    for (size_t i = 0; i < tripsadt->payment_count; i++) {
        if (tripsadt->arr_pagos[i] != NULL) {
            free(tripsadt->arr_pagos[i]->name); // ahora es una copia hecha con strdup
            free(tripsadt->arr_pagos[i]);
        }
    }
    free(tripsadt->arr_pagos); // liberamos el arreglo de punteros

    freeZone(tripsadt);
    free(tripsadt);
}
