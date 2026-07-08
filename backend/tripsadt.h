#ifndef TRIPS_ADT_H
#define TRIPS_ADT_H

typedef struct tripsCDT * tripsADT;
typedef struct barrio * barrioPTR;
/*
Codigos de error que devuelve el adt (conocidos y utilizados por el front)
*/
typedef enum {ADT_OK = 0, ADT_ERR_MEM} ADTERRCODE;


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
Crea un nuevo trips adt 
*/
tripsADT newtripsADT(void);

/*
Agrega una zona al array de zonas.
recibe un puntero a barrio 

alaracion para nosotros: 
    se agrega un PUNTERO a struct zona_inicio al array de zonas_inicio, no un struct
    
    DEVUELVE : 
        ->ADT_ERR_MEM si hubo algun problema al reservar memoria
        ->ERR_ZONE si hubo algun problema al agregar la zona

*/
ADTERRCODE addZone(tripsADT tripsadt, char * zone_name, barrioPTR b_inicio);

/*
Agrega un barrio al array de barrios y devuelve un puntero al barrio que agrego.
alaracion para nosotros: 
    se agrega un PUNTERO a struct barrio al array de barrios, no el struct 

retorna NULL si hubo algun error de asignacion

    DEVUELVE:
        ->NULL si hubo algun problema reservando memoria
        ->Puntero al barrio que agrego si todo salio bien.
*/
barrioPTR addBorough(tripsADT tripsadt, char * borough_name);

/*

Esta funcion va a requerir hacer la busqueda binaria por 
los vectores ORDENADOS resultantes de addZone y addBorough
Y ademas actualizar todos los campos de cada 
zona_inicio, zona_fin, barrio, horas, etc, osea todos los datos que necesitan las queries



pickup_day;pickup_month;pickup_year;pickup_hour;pickup_minute;pickup_second;duration_minutes;trip_distance;pu_location_id;do_location_id;payment_type;has_tips;has_tolls;has_extra_charges;fare_amount;total_amount

*/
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
)



/*
liberan los recursos del array de zonas y barrio
*/
void freeZone(tripsADT tripsadt);
void freeBorough(tripsADT tripsadt);
void freeTripsADT(tripsADT tripsadt);
#endif