#ifndef TRIPS_ADT_H
#define TRIPS_ADT_H
#include <stdlib.h>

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
 * Crea un nuevo ADT de viajes.
 * from_year / to_year: rango de años para filtrar (negativos = sin filtro).
 * payment_types: arreglo con los nombres de los medios de pago posibles.
 * payment_count: cantidad de elementos de payment_types.
 * Retorna NULL si falla la reserva de memoria.
 */
tripsADT newtripsADT(signed long from_year, signed long to_year, char ** payment_types, size_t payment_count);
/*
Agrega una zona al array de zonas.
recibe un puntero a barrio 

alaracion para nosotros: 
    se agrega un PUNTERO a struct zona_inicio al array de zonas_inicio, no un struct
    
    DEVUELVE : 
        ->ADT_ERR_MEM si hubo algun problema al reservar memoria
        ->ERR_ZONE si hubo algun problema al agregar la zona

*/
ADTERRCODE addZone(tripsADT tripsadt, int id, char * zone_name, char * b_inicio);
/*

Esta funcion va a requerir hacer la busqueda binaria por 
los vectores ORDENADOS resultantes de addZone y addBorough
Y ademas actualizar todos los campos de cada 
zona_inicio, zona_fin, barrio, horas, etc, osea todos los datos que necesitan las queries



pickup_day;pickup_month;pickup_year;pickup_hour;pickup_minute;pickup_second;duration_minutes;trip_distance;pu_location_id;do_location_id;payment_type;has_tips;has_tolls;has_extra_charges;fare_amount;total_amount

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
/* Iteradores para Q1 - voy a tener que agregar las siguientes cosas al TAD para recorrer
    aquellos vectores sin dimension fija zonas iniciales, zonas finales, barrios:
    toBegin = empieza en la primera posicion
    hasNext = se fija si hay siguiente --> con lo que voy a recorrer vec
    current = para guardar el nombre del lugar en el que estoy ahora parado
    next = pasa al siguiente elemento
*/
//comienzo en la primera zona
void toBegin_zonaInicial(tripsADT trips);
//me fijo si tiene sigueinte zona o si ya llegue al final
int hasNext_zonaInicial(tripsADT trips);
//copio en name la zona en la que etoy parada
void current_zonaInicial(tripsADT trips, char * name);

//me voy a la proxima zona de incio
void next_zonaInicial(tripsADT trips);
//iteradores de la zona de fin
void toBegin_zonaFinal(tripsADT trips);

int hasNext_zonaFin(tripsADT trips);

void next_zonaFin(tripsADT trips);

void setOutsideZoneId(tripsADT adt, int id);

ADTERRCODE getZonaFinData(tripsADT trips, char * name_zona_fin, int *total_trips);

ADTERRCODE getLongestZonaFin(tripsADT trips, char * name, int *distance, fecha * date, hora * tiempo);

void toBegin_barrio(tripsADT trips);

ADTERRCODE hasNext_barrio(tripsADT trips);

ADTERRCODE current_barrio(tripsADT trips, char * barrio_name);

void next_barrio(tripsADT trips);

ADTERRCODE getBarrioData(tripsADT trips, int hora, long int * propinas, long int *peajes, long int *extra, int *nA);

ADTERRCODE getPagosData(tripsADT trips, int metodo, long int * porcentaje, char * payment_type);

void calcular_porcentajes(tripsADT tripsadt);

/*
liberan los recursos del array de zonas y barrio
*/
void freeTripsADT(tripsADT tripsadt);
#endif