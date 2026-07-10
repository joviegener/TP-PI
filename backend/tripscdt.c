#include <stdlib.h>
#include <string.h>
#include "tripsadt.h"
#include "compare.h"
#include <stdbool.h>

#ifdef NYC
    typedef enum { PAY_CARD = 0, PAY_CASH, PAY_DISPUTE, PAY_FLEX, PAY_NO_CHARGE, PAYMENT_COUNT } PaymentType;
    
    // Constantes de texto para Nueva York
    #define STR_PAY_CARD      "Credit card"
    #define STR_PAY_CASH      "Cash"
    #define STR_PAY_DISPUTE   "Dispute"
    #define STR_PAY_FLEX      "Flex Fare trip"
    #define STR_PAY_NO_CHARGE "No charge"

#elif defined(CHI)
    typedef enum { PAY_CREDIT = 0, PAY_CASH, PAY_DISPUTE, PAY_MOBILE, PAY_NO_CHARGE, PAY_PRCARD, PAYMENT_COUNT } PaymentType;
    
    // Constantes de texto para Chicago
    #define STR_PAY_CREDIT    "Credit Card"
    #define STR_PAY_CASH      "Cash"
    #define STR_PAY_DISPUTE   "Dispute"
    #define STR_PAY_MOBILE    "Mobile"
    #define STR_PAY_NO_CHARGE "No Charge"
    #define STR_PAY_PRCARD    "Prcard"
#endif

typedef struct barrio * barrioPTR;
/*
Constantes simbolicas utilizadas dentro del adt (desconocidas para el front)
*/
#define CDT_AMMOUNT 1
#define ZONE_BLOCK 10
#define BOROUGH_BLOCK 5
#define HOURS 24    
#define INVALID -1
#define INVALID_YEAR -1


typedef struct datos_de_pago{
    char * name; 
    int cant_mismo_inicio_fin; //total de viajes que iniciaron y terminaron en la misma zona y que usaron este medio de pago
    int total_viajes; //total de viajes con este medio de pago
    double porcentaje;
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
	const char * name;
	
	//fecha y hora de inicio del viaje de zona_inicio a zona_fin
	fecha fecha_i;
	hora hora_i;
    size_t duration_minutes;
	
    double dist; //distancia en millas del viaje
} longest_zona_fin;

typedef struct zona_inicio{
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
    datos_de_pago * arr_pagos[PAYMENT_COUNT];

}tripsCDT;

/**
 * Realiza una búsqueda binaria genérica en un arreglo de punteros.
 * arr -> Arreglo genérico de punteros (void **).
 * ammount -> Cantidad actual de elementos en el arreglo.
 * target -> String a buscar.
 * cmp -> Puntero a la función que compara el elemento con el target.
 * found -> Puntero a bool donde se guardará true si se encontró, o false si no.
 * int -> El índice donde se encuentra el elemento, o el índice exacto donde DEBE insertarse si no existe.
 */
static size_t binarySearch(void ** arr, size_t ammount, const void * target, int (*cmp)(const void *, const void *), bool * found);
/**
 * growArray: Agranda un bloque de memoria si la cantidad de elementos alcanzó la capacidad.
 * Retorna ADT_OK si todo salió bien (o si no fue necesario agrandar).
 * Retorna ADT_ERR_MEM si falló el realloc.
 */
static ADTERRCODE growArray(void ** array, size_t * capacity, size_t ammount, size_t blockSize, size_t elemSize);

/*
Agrega un barrio al array de barrios y devuelve un puntero al barrio que agrego.
alaracion para nosotros: 
    se agrega un PUNTERO a struct barrio al array de barrios, no el struct 

retorna NULL si hubo algun error de asignacion

    DEVUELVE:
        ->NULL si hubo algun problema reservando memoria
        ->Puntero al barrio que agrego si todo salio bien.
*/
static barrioPTR addBorough(tripsADT tripsadt, char * borough_name);

static void freeBorough(tripsADT tripsadt);

static ADTERRCODE insertZonaFin(zona_inicio * zona_i_ptr, char * zona_fin_name, size_t insert_idx);

static void cargarDatosLongest(longest_zona_fin * dest, const char * name, const fecha * f, const hora * h, size_t duration, double dist);
static int compararCronologia(const fecha * f1, const hora * h1, const fecha * f2, const hora * h2);

static int getPaymentIndex(const char * payment_type);

static bool IsYearInFilterRange(const tripsADT tripsadt, size_t trip_year);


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
    for(int i = 0; i < PAYMENT_COUNT; i++){
        if (tripsadt->arr_pagos[i]->total_viajes > 0) {
            
            tripsadt->arr_pagos[i]->porcentaje = (double)tripsadt->arr_pagos[i]->cant_mismo_inicio_fin / tripsadt->arr_pagos[i]->total_viajes;
        } else {
            tripsadt->arr_pagos[i]->porcentaje = 0.0;
        }
    }
    qsort(tripsadt->arr_pagos, PAYMENT_COUNT, sizeof(datos_de_pago *), compare_pagos);
}
static int getPaymentIndex(const char * payment_type) {
    #ifdef NYC
        if (strcmp(payment_type, STR_PAY_CARD) == 0){
            return PAY_CARD;
        }  
        if (strcmp(payment_type, STR_PAY_CASH) == 0){ 
            return PAY_CASH;
        }
        if (strcmp(payment_type, STR_PAY_DISPUTE) == 0){
            return PAY_DISPUTE;
        }
        if (strcmp(payment_type, STR_PAY_FLEX) == 0){
            return PAY_FLEX;
        }
        if (strcmp(payment_type, STR_PAY_NO_CHARGE) == 0){
            return PAY_NO_CHARGE;
        }
    #elif defined(CHI)
        if (strcmp(payment_type, STR_PAY_CREDIT) == 0){
            return PAY_CREDIT;
        }
        if (strcmp(payment_type, STR_PAY_CASH) == 0){
            return PAY_CASH;
        }
        if (strcmp(payment_type, STR_PAY_DISPUTE) == 0){
            return PAY_DISPUTE;
        }
        if (strcmp(payment_type, STR_PAY_MOBILE) == 0){
            return PAY_MOBILE;
        }
        if (strcmp(payment_type, STR_PAY_NO_CHARGE) == 0){
            return PAY_NO_CHARGE;
        }
        if (strcmp(payment_type, STR_PAY_PRCARD) == 0){
            return PAY_PRCARD;
        }
    #endif
    return INVALID; // Por si viene un valor inválido o no reconocido
}

/**
 * Realiza una búsqueda binaria genérica en un arreglo de punteros.
 * Si no encuentra el elemento, devuelve el índice exacto donde debería insertarse.
 * * @param arr Arreglo genérico de punteros (void **).
 * @param ammount Cantidad actual de elementos en el arreglo.
 * @param target String (nombre) a buscar.
 * @param cmp Puntero a la función de comparación (el criterio).
 * @param found Puntero a bool que será 'true' si existe, o 'false' si no.
 * @return int El índice del elemento, o el índice de inserción si no existe.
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

tripsADT newtripsADT(signed long from_year, signed long to_year){

    tripsADT new_adt = calloc(CDT_AMMOUNT, sizeof(tripsCDT));
    if (new_adt == NULL) {
        return NULL;
    }
    new_adt->from_year = from_year;
    new_adt->to_year = to_year;
    new_adt->outside_zone_id = INVALID;

    // Reservamos memoria e inicializamos cada estructura de pago individualmente
    for (int i = 0; i < PAYMENT_COUNT; i++) {
        new_adt->arr_pagos[i] = malloc(sizeof(datos_de_pago));
        if (new_adt->arr_pagos[i] == NULL) {
            // deberías liberar los anteriores y el new_adt para evitar leaks.
            for (int j = 0; j < i; j++) {
                free(new_adt->arr_pagos[j]);
            }
            free(new_adt);
            return NULL;
        }
        //inicializo los contadores en 0
        new_adt->arr_pagos[i]->cant_mismo_inicio_fin = 0;
        new_adt->arr_pagos[i]->total_viajes = 0;
        new_adt->arr_pagos[i]->porcentaje = 0.0;
	    new_adt->arr_pagos[i]->name = NULL; // Por las dudas
    }

    // Inicializamos los nombres estáticos de los medios de pago para la Query 4
    #ifdef NYC
        new_adt->arr_pagos[PAY_CARD]->name = STR_PAY_CARD;
        new_adt->arr_pagos[PAY_CASH]->name = STR_PAY_CASH;
        new_adt->arr_pagos[PAY_DISPUTE]->name = STR_PAY_DISPUTE;
        new_adt->arr_pagos[PAY_FLEX]->name = STR_PAY_FLEX;
        new_adt->arr_pagos[PAY_NO_CHARGE]->name = STR_PAY_NO_CHARGE;
    #elif defined(CHI)
        new_adt->arr_pagos[PAY_CREDIT]->name = STR_PAY_CREDIT;
        new_adt->arr_pagos[PAY_CASH]->name = STR_PAY_CASH;
        new_adt->arr_pagos[PAY_DISPUTE]->name = STR_PAY_DISPUTE;
        new_adt->arr_pagos[PAY_MOBILE]->name = STR_PAY_MOBILE;
        new_adt->arr_pagos[PAY_NO_CHARGE]->name = STR_PAY_NO_CHARGE;
        new_adt->arr_pagos[PAY_PRCARD]->name = STR_PAY_PRCARD;
    #endif

    return new_adt;
}

ADTERRCODE addZone(tripsADT tripsadt, int id, char * zone_name, char * b_inicio){
    /*
        Que tengo que hacer:
            1-> Crear la zona con un malloc 
            2->asignarle una copa del nombre.
            3->Guadar el puntero de zona inicio en arr_zonas_inicio del tripsadt
    */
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
    //PRIMERO QUE NADA ORDENO EL VECTOR DE ZONAS POR ID y barrios Por nombre
    static int sorted = 0;
    if(sorted == 0){
        sorted = 1;
        //ordeno vector de zonas en base al id
        qsort(tripsadt->arr_zonas_inicio, tripsadt->zone_ammount, sizeof(*tripsadt->arr_zonas_inicio), cmpZonaInicioIDQsort);
    }

    //busco la zona de inicio y fin con binary search por id en el vector de zonas inicio
    //para validar si existen en la ciudad, si no existen
    //no guardo ningun dato
    bool found_zonaI = false;
    size_t idx_zonaI = binarySearch((void**)tripsadt->arr_zonas_inicio, tripsadt->zone_ammount, &zona_i, cmpZonaIDBsearch, &found_zonaI);

    bool found_zonaF = false;
    size_t idx_zonaF = binarySearch((void**)tripsadt->arr_zonas_inicio, tripsadt->zone_ammount, &zona_f, cmpZonaIDBsearch, &found_zonaF);
    if(found_zonaI && found_zonaF){
        // si ambas zonas son validas, puedo continuar la ejecucion
        
        /*
            1)  Busco si la zona de fin esta o no en el vector de zonas de fin
                por NOMBRE, asi me devuelve el id donde insertar
        */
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
        //DATOS PARA LA QUERY 2
        //comparo distancia, la hora y fecha que me pasaron por parametro
        //con la fecha y hora del viaje mas largo.
        //si no hay viaje mas largo, creo la estructura y pongo la informacion
        //de la zona de fin que acabo de crear 
        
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
        //DATOS PARA LA QUERY 3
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

        // QUERY 4
        // Verificamos si el año del viaje actual entra en el rango configurado en el ADT
        if (IsYearInFilterRange(tripsadt, fecha_inicio->anio)) {
            
            int pay_idx = getPaymentIndex(payment_type);
            
            // Si el medio de pago es válido y se encuentra mapeado en el enum
            if (pay_idx != INVALID_YEAR) {
                // 1. Incrementamos siempre el total de viajes para este medio de pago
                tripsadt->arr_pagos[pay_idx]->total_viajes++;

                // 2. Si inició y terminó en la misma zona, sumamos al contador específico
                if (strcmp(aux_zonaI->name, aux_name) == 0) {
                    tripsadt->arr_pagos[pay_idx]->cant_mismo_inicio_fin++;
                }
            }
        }
    }
    return ADT_OK;
}
size_t addedZones(tripsADT adt){
    return adt->zone_ammount;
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
        return ADT_ERR_MEM;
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
    if(trips == NULL || trips->arr_zonas_inicio == NULL) {
        return ADT_ERR_NO_ZONES ;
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
//me fijo si tiene sigueinte zona o si ya llegue al final
ADTERRCODE hasNext_barrio(tripsADT trips){
    if(trips == NULL){
        return ADT_ERR_NO_BOROUGH;
    }
    return trips->currentBarrioIdx < trips->barrio_ammount;
}

//copio en name la zona en la que etoy parada
ADTERRCODE current_barrio(tripsADT trips, char * barrio_name){
    if (trips == NULL || trips->barrio_ammount == 0 || trips->barrio_arr == NULL){
        return ADT_ERR_NO_BOROUGH;
    }
    strcpy(barrio_name, trips->barrio_arr[trips->currentBarrioIdx]->name);
    return ADT_OK;
}
//me voy a la proxima zona de incio
void next_barrio(tripsADT trips){
    if (hasNext_barrio(trips) == ADT_ERR_NO_BOROUGH){
        return;
    }
    trips->currentBarrioIdx++;
}
ADTERRCODE getBarrioData(tripsADT trips, int hora, long int * propinas, long int *peajes, long int *extra, int *nA){
    if(trips == NULL || trips->barrio_arr == NULL ) {
        return ADT_ERR_FAIL; 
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

    if(metodo < 0 || metodo >= PAYMENT_COUNT){
        return ADT_PAGOS_OUT_OF_IDX;
    }
    if (trips->arr_pagos[metodo] == NULL) {
        return ADT_ERR_NO_PAY; // no hay datos estructurados para ese método
    }
    *porcentaje = (long int)(trips->arr_pagos[metodo]->porcentaje * 10000);    
    strcpy(payment_type,trips->arr_pagos[metodo]->name);
    return ADT_OK;
}

/* --- COMPARACIONES PARA QSORT (Doble Puntero) --- */


// Ordenar el vector principal por ID (usando enteros)
int cmpZonaInicioIDQsort(const void * a, const void * b) {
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
// Para Query 1 y 2: Ordenar el vector principal alfabéticamente al final
int cmpZonaInicioNombreQsort(const void * a, const void * b) {
    const zona_inicio * const * ptrA = (const zona_inicio * const *)a;
    const zona_inicio * const * ptrB = (const zona_inicio * const *)b;
    return strcmp((*ptrA)->name, (*ptrB)->name);
}

/* --- COMPARACIONES PARA BINARYSEARCH --- */

/**
 * cmpZonaIDBsearch: Compara el ID de una zona (struct) con un ID buscado (int).
 * Sirve tanto para validar pu_location_id como do_location_id en el vector principal.
 * * @param elemento: Puntero a la estructura zona_inicio (casteado de void *)
 * @param targetID: Puntero al entero del ID que se está buscando
 */
int cmpZonaIDBsearch(const void * elemento, const void * targetPtr) {
    const zona_inicio * zi = (const zona_inicio *)elemento;
    const int * targetID = (const int *)targetPtr; // Casteo correcto a int*

    if (zi->id < *targetID) {
        return -1;
    } else if (zi->id > *targetID) {
        return 1;
    }
    return 0;
}

// Para tu inserción ordenada en arr_zonas_fin (alfabético por nombre)
int cmpZonaFinNombreBsearch(const void * elemento, const void * targetNamePtr) {
    const zona_fin * zf = (const zona_fin *)elemento;
    const char * targetName = (const char *)targetNamePtr;
    return strcmp(zf->name, targetName);
}

// Para ordenar por orden alfabetico los barrios y para binary search
int cmpBarrioNombreBsearch(const void * elemento, const void * targetNamePtr) {
    const barrio * b = (const barrio *)elemento; 
    const char * targetName = (const char *)targetNamePtr; // Casteo adentro
    return strcmp(b->name, targetName);
}
int compare_pagos(const void * a, const void * b){
    // 1. Castear los punteros genéricos. 
    // Como el arreglo contiene (datos_de_pago *), qsort pasa un (datos_de_pago **)
    const datos_de_pago * pago_a = *(const datos_de_pago **)a;
    const datos_de_pago * pago_b = *(const datos_de_pago **)b;

    // 2. Comparación por porcentaje descendente (de mayor a menor)
    if (pago_a->porcentaje > pago_b->porcentaje) {
        return -1; 
    }
    if (pago_a->porcentaje < pago_b->porcentaje) {
        return 1;
    }

    // 3. Desempate alfabético ascendente (A-Z) en caso de igual porcentaje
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
    
    // Liberamos las estructuras de datos de pago individuales
    for (size_t i = 0; i < PAYMENT_COUNT; i++) {
        if (tripsadt->arr_pagos[i] != NULL) {
            free(tripsadt->arr_pagos[i]); 
            // NOTA: No liberamos ->name porque son literales asignados directamente
        }
    }
    freeZone(tripsadt);
    free(tripsadt);
}
