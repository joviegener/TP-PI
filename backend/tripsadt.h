#ifndef TRIPS_ADT_H
#define TRIPS_ADT_H
#include <stdlib.h>
#include <stdbool.h>
typedef struct tripsCDT * tripsADT;

/*
Codigos de error que devuelve el adt (conocidos y utilizados por el front)
*/
typedef enum {
    ADT_OK = 0,
    ADT_ERR_MEM,
    ADT_PAGOS_OUT_OF_IDX,
    ADT_ERR_NO_PAY,
    ADT_ERR_NO_ZONES,
    ADT_ERR_NO_ADT,
    ADT_ERR_NO_BOROUGH,
    ADT_ERR_NO_LONGEST
} ADTERRCODE;

/* Estructuras para que el usuario envie la informacion de fechas y horas */
typedef struct fecha{
	int dia;
	int mes;
	int anio;
}fecha;

typedef struct hora{
	int hora;
	int minutos;
	int segundos;
}hora;



/*
    Crea un nuevo ADT de viajes.
    from_year / to_year: rango de años para filtrar (negativos = sin filtro).
    payment_types: arreglo con los nombres de los medios de pago posibles.
    payment_count: cantidad de elementos de payment_types.
    Retorna NULL si falla la reserva de memoria. ADT_OK en caso contrario
 */
tripsADT newtripsADT(signed long from_year, signed long to_year, char ** payment_types, size_t payment_count);


/*
    Agrega una zona al array de zonas.
    Recibe el tad, el id de la zona, el nombre de la zona y el nombre del barrio al que pertenece.
    Retorna ADT_ERR_MEM si hubo algun problema al reservar memoria y ADT_OK si todo salio bien
*/
ADTERRCODE addZone(tripsADT tripsadt, int id, char * zone_name, char * b_inicio);



/*
    Registra un viaje en el ADT.
    Recibe el tad, la fecha y hora de inicio, la duracion en minutos, la distancia del viaje normalizada, el id de la zona de inicio y fin, el metodo de pago y si hubo propinas, peajes o cargos extra, ademas del monto total del viaje.
    Retorna ADT_ERR_MEM si hubo algun problema al reservar memoria y ADT_OK si todo salio bien
*/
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
);





/* ITERADORES PARA Q1/Q2 */
/* ACLARACION PARA TODO ITERADOR: 
    Debe llamar a toBegin antes de llamar a hasNext o current 
    Para llamar a next debe primero asegurarse de que haya un elemento siguiente con hasNext 
*/

/* PARA LA ZONA DE INICIO */
/*
    Coloca al iterador en la primera zona 
    Recibe el tad y no retorna nada
*/
void toBegin_zonaInicial(tripsADT trips);

/*
    Verifica si hay una zona de inicio siguiente a la posicion actual.
    Recibe el tad. Retorna 1 si la hay, 0 si no la hay.
*/
int hasNext_zonaInicial(tripsADT trips);

/*
    Recibe el tad y un puntero a char donde se copiara el nombre de la zona de inicio actual.
    No retorna nada.
*/
void current_zonaInicial(tripsADT trips, char * name);

/*
    Avanza el iterador a la siguiente zona de inicio.
    Recibe el tad y no retorna nada.
*/
void next_zonaInicial(tripsADT trips);

/* PARA LA ZONA DE FIN */

/*
    Coloca al iterador en la primera zona de fin de la zona de inicio actual.
    Recibe el tad y no retorna nada.
*/
void toBegin_zonaFinal(tripsADT trips);

/*
    Verifica si hay una zona de fin siguiente a la posicion actual.
    Recibe el tad. Retorna 1 si la hay, 0 si no la hay.
*/
int hasNext_zonaFin(tripsADT trips);

/*
    Recibe el tad y avanza a la sigueinte zona de fin. No retorna nada.
*/
void next_zonaFin(tripsADT trips);


/*
    Recibe el tad y un numero de identificacion de una zona para ignorarla en las queries que requieren que los viajes no provengan de esta zona. No retorna nada.
*/
void setOutsideZoneId(tripsADT adt, int id);

/*
    Recibe el tad y un puntero a char donde se copiara el nombre de la zona de fin actual, y un puntero a int donde se copiara la cantidad de viajes que hubo desde la zona de inicio actual hacia la zona de fin actual.
    Retorna ADT_ERR_NO_ADT si el tad es NULL, ADT_ERR_NO_ZONES si no hay zonas cargadas, y ADT_OK si todo salio bien.
*/
ADTERRCODE getZonaFinData(tripsADT trips, char * name_zona_fin, int *total_trips);


/*
    Recibe el tad y punteros a int, fecha y hora donde se copiara la distancia del viaje mas largo desde la zona de inicio actual hacia cualquier zona de fin, y la fecha y hora en que se realizo ese viaje.
    Retorna ADT_ERR_NO_ADT si el tad es NULL, ADT_ERR_NO_ZONES si no hay zonas cargadas, ADT_ERR_NO_LONGEST si no hay viajes registrados desde la zona de inicio actual, y ADT_OK si todo salio bien.
*/
ADTERRCODE getLongestZonaFin(tripsADT trips, char * name, int *distance, fecha * date, hora * tiempo);


/* 
    Recibe el tad y coloca al iterador de barrios en la primera posicion. No retorna nada.
*/
void toBegin_barrio(tripsADT trips);

/*
    Recibe el tad y verifica si hay un barrio siguiente a la posicion actual. Retorna verdadero si hay siguiente, falso si no
*/
bool hasNext_barrio(tripsADT trips);

/*
    Recibe el tad y un puntero a char donde se copiara el nombre del barrio actual. Retorna ADT_ERR_NO_BOROUGH si no hay barrios cargados, y ADT_OK si todo salio bien.
*/
ADTERRCODE current_barrio(tripsADT trips, char * barrio_name);

/*
    Recibe el tad y avanza al siguiente barrio. No retorna nada.
*/
void next_barrio(tripsADT trips);

/*
    Recibe el tad y un puntero a char donde se copiara el nombre del barrio actual. Retorna ADT_ERR_NO_BOROUGH si no hay barrios cargados, y ADT_OK si todo salio bien.
*/
ADTERRCODE getBarrioData(tripsADT trips, int hora, long int * propinas, long int *peajes, long int *extra, int *nA);

/*
    Recibe el tad, un metodo de pago y punteros a long int y char donde se copiara el porcentaje de viajes con ese metodo de pago y el nombre del metodo de pago. Retorna ADT_PAGOS_OUT_OF_IDX si el metodo de pago no existe, ADT_ERR_NO_PAY si no hay viajes registrados con ese metodo de pago, y ADT_OK si todo salio bien.
*/
ADTERRCODE getPagosData(tripsADT trips, int metodo, long int * porcentaje, char * payment_type);

/*
    Recibe el tad y calcula los porcentajes de viajes con propinas, peajes y cargos extra para cada metodo de pago. No retorna nada.
*/
void calcular_porcentajes(tripsADT tripsadt);

/*
    Recibe el tad y libera los recursos del array de zonas y barrio
*/
void freeTripsADT(tripsADT tripsadt);
#endif