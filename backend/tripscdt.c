#include <stdlib.h>
#include <string.h>
#include "tripsadt.h"
#include "compare.h"
#include <stdbool.h>

#ifdef NYC
    typedef enum { PAY_CARD = 0, PAY_CASH, PAY_DISPUTE, PAY_FLEX, PAY_NO_CHARGE, PAYMENT_COUNT } PaymentType;
#elif defined(CHI)
    typedef enum { PAY_CREDIT = 0, PAY_CASH, PAY_DISPUTE, PAY_MOBILE, PAY_NO_CHARGE, PAY_PRCARD, PAYMENT_COUNT } PaymentType;
#endif

/*
Constantes simbolicas utilizadas dentro del adt (desconocidas para el front)
*/
#define CDT_AMMOUNT 1
#define ZONE_BLOCK 10
#define BOROUGH_BLOCK 5
#define HOURS 24


/**
 * Realiza una búsqueda binaria genérica en un arreglo de punteros.
 * arr -> Arreglo genérico de punteros (void **).
 * ammount -> Cantidad actual de elementos en el arreglo.
 * target -> String a buscar.
 * cmp -> Puntero a la función que compara el elemento con el target.
 * found -> Puntero a bool donde se guardará true si se encontró, o false si no.
 * size_t -> El índice donde se encuentra el elemento, o el índice exacto donde DEBE insertarse si no existe.
 */
static int binarySearch(void ** arr, size_t ammount, const char * target, int (*cmp)(const void *, const char *), bool * found);


/**
 * growArray: Agranda un bloque de memoria si la cantidad de elementos alcanzó la capacidad.
 * Retorna ADT_OK si todo salió bien (o si no fue necesario agrandar).
 * Retorna ADT_ERR_MEM si falló el realloc.
 */
static ADTERRCODE growArray(void ** array, size_t * capacity, size_t ammount, size_t blockSize, size_t elemSize);

typedef struct datos_de_pago{
    char * name;
    int cant_mismo_inicio_fin; //total de viajes que iniciaron y terminaron en la misma zona y que usaron este medio de pago
    int total_viajes; //total de viajes con este medio de pago
} datos_de_pago;

typedef struct datos_hora {
    // Acumuladores (Sumas) de montos totales
    double monto_total_propinas;      
    double monto_total_peajes;        
    double monto_total_cargos_extra;  

    //cantidad de viajes donde hubo propinas, peajes, cargos extra
    unsigned long cant_viajes_propinas;     
	unsigned long cant_viajes_peajes;       
    unsigned long cant_viajes_cargos_extra; 
} datos_hora;

typedef struct barrio{
	char * name;
	datos_hora datos_horas_arr[HOURS]; //como es un vector de horas ( 0 a 23 ) deberia ser fijo, despues lo cambiamos    
}barrio;

typedef struct zona_fin{
	
	//nombre de la zona de fin
	char * name;

    //cantidad de viajes entre zona inicio y zona fin
    int cant_viajes;
}zona_fin;

typedef struct longest_zona_fin{
	
	//nombre de la zona de fin
	char * name;
	
	//fecha y hora de inicio del viaje de zona_inicio a zona_fin
	fecha fecha_inicio;
	hora hora_inicio;

	double dist; //distancia en millas del viaje
} longest_zona_fin;

typedef struct zona_inicio{
	char * name;
	barrio * barrio_inicio; //puntero al barrio al que pertenece la zona de inicio
    longest_zona_fin * longest_distance_trip; //puntero al viaje con mayor distancia en millas
	zona_fin **arr_zonas_fin; 
    size_t zona_fin_ammount;
    size_t zona_fin_capacity;
} zona_inicio;

typedef struct tripsCDT{

    zona_inicio **arr_zonas_inicio;
    barrio **barrio_arr;

    size_t zone_capacity;
    size_t zone_ammount;

    size_t barrio_capacity;
    size_t barrio_ammount;

    //array donde voy a almacenar en cada medio de pago
    //la cantidad de viajes que tuvieron la misma zona de inicio que de fin
    //y la cantidad total de viajes.
    datos_de_pago arr_pagos[PAYMENT_COUNT];

}tripsCDT;

/**
 * Realiza una búsqueda binaria genérica en un arreglo de punteros.
 * Si no encuentra el elemento, devuelve el índice exacto donde debería insertarse.
 * * @param arr Arreglo genérico de punteros (void **).
 * @param ammount Cantidad actual de elementos en el arreglo.
 * @param target String (nombre) a buscar.
 * @param cmp Puntero a la función de comparación (el criterio).
 * @param found Puntero a bool que será 'true' si existe, o 'false' si no.
 * @return size_t El índice del elemento, o el índice de inserción si no existe.
 */
static int binarySearch(void ** arr, int ammount, const char * target, int (*cmp)(const void *, const char *), bool * found) {
    
    // Paso 1: Manejo de arreglo vacío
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
    return low;
}
static ADTERRCODE growArray(void ** array, size_t * capacity, size_t ammount, size_t blockSize, size_t elemSize) {
    // Solo agrandamos si no hay más espacio
    if (ammount < *capacity) {
        return ADT_OK;
    }

    size_t newCap = *capacity + blockSize;
    // Usamos realloc y un puntero auxiliar para validar (Requisito 713) [4]
    void * aux = realloc(*array, newCap * elemSize);
    
    if (aux == NULL) {
        return ADT_ERR_MEM;
    }

    // Actualizamos el puntero original y la capacidad
    *array = aux;
    *capacity = newCap;
    return ADT_OK;
}

tripsADT newtripsADT(void){

    return calloc(CDT_AMMOUNT, sizeof(tripsCDT));

}
ADTERRCODE addZone(tripsADT tripsadt, char * zone_name, barrioPTR b_inicio){
    /*
        Que tengo que hacer:
            1-> Crear la zona con un malloc 
            2->asignarle una copa del nombre.
            3->Guadar el puntero de zona inicio en arr_zonas_inicio del tripsadt
    */

    zona_inicio * new_zona = malloc(sizeof(zona_inicio)); //new_zona -> puntero a struct zona_inicio
    if(new_zona == NULL){
        return ADT_ERR_MEM;
    }

    new_zona->name = strdup(zone_name);
    if (new_zona->name == NULL) {
        free(new_zona);
        return ADT_ERR_MEM;
    }
    new_zona->barrio_inicio = b_inicio;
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
barrioPTR addBorough(tripsADT tripsadt, char * borough_name){

    barrioPTR new_barrio = malloc(sizeof(barrio));
    
    if(new_barrio == NULL){
        return NULL;
    }

    new_barrio->name = strdup(borough_name);
    if(new_barrio->name == NULL){
        free(new_barrio);
        return NULL;
    }

    //inicializo en 0 todos los struct horas
    for(int i = 0; i < HOURS; i++){
        new_barrio->datos_horas_arr[i].monto_total_propinas = 0;
        new_barrio->datos_horas_arr[i].monto_total_peajes = 0;
        new_barrio->datos_horas_arr[i].monto_total_cargos_extra = 0;
        new_barrio->datos_horas_arr[i].cant_viajes_propinas = 0;
        new_barrio->datos_horas_arr[i].cant_viajes_peajes = 0;
        new_barrio->datos_horas_arr[i].cant_viajes_cargos_extra = 0;
    }

    /*
    Falta hacer la busqueda binaria para encontrar si el barrio ya fue o no agregado para saber
    si es necesario agrandar el vector de barrios o no.
    */

    ADTERRCODE err = growArray((void**)&(tripsadt->barrio_arr), &tripsadt->barrio_capacity, tripsadt->barrio_ammount, BOROUGH_BLOCK, sizeof(*tripsadt->barrio_arr));   
    if (err != ADT_OK){
        free(new_barrio->name);
        free(new_barrio);
        return NULL;
    }

    //una vez ya agrandado el vector, agreo new_zona.
    tripsadt->barrio_arr[tripsadt->barrio_ammount] = new_barrio;
    tripsadt->barrio_ammount++;

    return new_barrio;
}

ADTERRCODE registerTripData(
    tripsADT tripsadt, 
    fecha * fecha_i, 
    hora * hora_i, 
    size_t duration_minutes, 
    double trip_dist, 
    char * zona_i, 
    char * zona_f, 
    char * payment_type, 
    bool has_tips, 
    bool has_tolls, 
    bool has_extra_charges,
    double fare_amount,
    double total_amount
){

    /*
    QUERY 1: que datos necesito guardar y donde?
    Necesito guardar:
        zona de fin
    Operaciones:
        zona_fin->cant_viajes++;
    
    Como encuentro la zona fin:
        binary search para indexar zona inicio
        binary search en zonas fin para ver si ya fue agregada

        si no fue agregada -> la agrego (reservar memoria, etc) y hago cant_viajes++
        si fue agregada -> hago cant_viajes++ y listo
    */


}


void static freeZonaFin(zona_inicio * zonaInicio) {
    // Si el array de punteros es NULL (ej: no hubo viajes), no hacemos nada
    if (zonaInicio->arr_zonas_fin == NULL) return;

    for (int i = 0; i < zonaInicio->zona_fin_ammount; i++) {
       // arr_zonas_fin[i] es un PUNTERO, usamos ->
       free(zonaInicio->arr_zonas_fin[i]->name); // Liberamos el nombre (strdup)
       free(zonaInicio->arr_zonas_fin[i]);       // Liberamos el struct zona_fin
    }
    free(zonaInicio->arr_zonas_fin); // Liberamos el vector de punteros
}

void freeZone(tripsADT tripsadt) {
    for (int i = 0; i < tripsadt->zone_ammount; i++) {
        // arr_zonas_inicio[i] es un PUNTERO, usamos ->
        free(tripsadt->arr_zonas_inicio[i]->name);
        
        /* No hay que liberar barrio_inicio, Los barrios se liberan en su propia función freeBorough. */
        
        // Liberar el viaje más largo si existe
        if (tripsadt->arr_zonas_inicio[i]->longest_distance_trip != NULL) {
            //si no pongo este if, y longest_distance_trip es NULL entonces NULL->name da un segfault
            free(tripsadt->arr_zonas_inicio[i]->longest_distance_trip->name);
            free(tripsadt->arr_zonas_inicio[i]->longest_distance_trip);
        }
        
        // Liberar el vector interno de zonas de fin
        freeZonaFin(tripsadt->arr_zonas_inicio[i]);
        
        //liberar el struct zona_inicio actual
        free(tripsadt->arr_zonas_inicio[i]);
    }
    free(tripsadt->arr_zonas_inicio); // Liberamos el vector de punteros raíz
}

void freeBorough(tripsADT tripsadt){

    for(int i = 0; i < tripsadt->barrio_ammount; i++){
        free(tripsadt->barrio_arr[i]->name);
        free(tripsadt->barrio_arr[i]);
    }
    free(tripsadt->barrio_arr);

}

void freeTripsADT(tripsADT tripsadt){
    free(tripsadt);
}
