#include <stdlib.h>
#include "tripsadt.h"

/*
Constantes simbolicas utilizadas dentro del adt (desconocidas para el front)
*/
#define CDT_AMMOUNT 1
#define ZONE_BLOCK 10
#define HOURS 24

typedef struct datos_de_pago{
    char * name;
    int cant_mismo_inicio_fin; //total de viajes que iniciaron y terminaron en la misma zona y que usaron este medio de pago
    int total_viajes; //total de viajes con este medio de pago
} datos_de_pago;

struct fecha{
	int dia;
	int mes;
	int anio;
}

struct hora{
	int hora;
	int minutos;
	int segundos;
}

typedef struct datos_horas {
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
	datos_horas datos_horas_arr[HOURS]; //como es un vector de horas ( 0 a 23 ) deberia ser fijo, despues lo cambiamos    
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
	struct fecha;
	struct hora;

	double dist; //distancia en millas del viaje
} zona_fin;

typedef struct zona_inicio{
	char * name;
	barrio * barrio_inicio; //puntero al barrio al que pertenece la zona de inicio
    longest_zona_fin * longest_distance_trip; //puntero al viaje con mayor distancia en millas
	zona_fin **arr_zonas_fin; 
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

tripsADT newtripsADT(void){

    return calloc(CDT_AMMOUNT, sizeof(tripsCDT));

}
ADTERRCODE addZone(tripsADT tripsadt, char * zone_name, barrio * b_inicio){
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
    
    //verificar si hay espacio en tripsadt->arr_zonas_inicio
    if(tripsadt->zone_capacity <= tripsadt->zone_ammount){
        //si realloc falla nos devuelve null, si le asignamos eso a arr_zonas_inicio y perdemos la referencia al contenido
        //que ya tiene el array.
        zona_inicio ** aux = realloc(tripsadt->arr_zonas_inicio, (tripsadt->zone_capacity + ZONE_BLOCK) * sizeof(*tripsadt->arr_zonas_inicio));

        if (aux == NULL) {
            free(new_zona->name);
            free(new_zona); //fallo el realloc y no pude agregar la zona neva
            return ADT_ERR_MEM; 
        }
        //Una vez validado, actualizar el puntero real 
        tripsadt->arr_zonas_inicio = aux; 
        tripsadt->zone_capacity += ZONE_BLOCK
    
    }

    //una vez ya agrandado el vector, agreo new_zona.
    tripsadt->arr_zonas_inicio[tripsadt->zone_ammount] = new_zona;
    tripsadt->zone_ammount++;

    return ADT_OK;
}
barrio * addBorough(tripsADT tripsadt, char * borough_name){

    barrio * new_barrio = malloc(sizeof(barrio));
    
    if(new_barrio == NULL){
        return NULL;
    }

    new_barrio->name = strdup(borough_name);
    if(new_barrio->name = NULL){
        free(new_barrio);
        return NULL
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

    //agrego el barrio al array de barrios
    if(tripsadt->barrio_capacity <= tripsadt->barrio_ammount){

    }
    
}