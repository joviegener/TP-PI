#include <stdlib.h>
#include "tripsadt.h"

/*
Constantes simbolicas utilizadas dentro del adt (desconocidas para el front)
*/
#define CDT_AMMOUNT 1

//estos typedef van a estar definidos con constantes simbolicas del makefile como hizo brizu con ifndef. NO TE ALARMES LORE ESTA TODO BAJO CONTROL
typedef enum {
    CREDIT_CARD = 0,
    CASH,
    DISPUTE,
    NO_CHARGE,
    FLEX_FARE,  /* Específico de NYC */
    CANT_MEDIOS /* Esta constante guardará el tamaño total del array  */
} MediosDePagoNYC;

typedef enum {
    CREDIT_CARD = 0,
    CASH,
    DISPUTE,
    NO_CHARGE,
    MOBILE,     
    PRCARD,     
    CANT_MEDIOS /* Esta constante guardará el tamaño total del array (7) */
} MediosDePagoCHI;

struct datos_de_pago{
    char * name;
    int cant_mismo_inicio_fin; //total de viajes que iniciaron y terminaron en la misma zona y que usaron este medio de pago
    int total_viajes; //total de viajes con este medio de pago
}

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

struct datos_horas {
    // Acumuladores (Sumas) de montos totales
    double monto_total_propinas;      
    double monto_total_peajes;        
    double monto_total_cargos_extra;  

    //cantidad de viajes donde hubo propinas, peajes, cargos extra
    unsigned long cant_viajes_propinas;     
	unsigned long cant_viajes_peajes;       
    unsigned long cant_viajes_cargos_extra; 
};

struct barrio{
	char * name;
	struct datos_horas * datos_horas_arr; //como es un vector de horas ( 0 a 23 ) deberia ser fijo, despues lo cambiamos    
}

struct zona_fin{
	
	//nombre de la zona de fin
	char * name;
	
	//fecha y hora de inicio del viaje de zona_inicio a zona_fin
	struct fecha;
	struct hora;

	double dist; //distancia en millas del viaje

    //cantidad de viajes entre zona inicio y zona fin
    int cant_viajes;
}

struct zona_inicio{
	char * name;
	barrio * barrio_inicio; //puntero al barrio al que pertenece la zona de inicio
    zona_fin * longest_distance_trip; //puntero al viaje con mayor distancia en millas
	zona_fin * arr_zonas_fin; 
}

typedef struct tripsCDT{

    struct zona_inicio * arr_zonas_inicio;
    struct barrio * barrio_arr;

    size_t zone_capacity;
    size_t zone_ammount;

    size_t barrio_capacity;
    size_t barrio_ammount;

    //array donde voy a almacenar en cada medio de pago
    //la cantidad de viajes que tuvieron la misma zona de inicio que de fin
    //y la cantidad total de viajes.
    struct datos_de_pago arr_pagos[CANT_MEDIOS];
}tripsCDT;

tripsADT newtripsADT(void){

    return calloc(CDT_AMMOUNT, sizeof(tripsCDT));

}

ADTERRCODE addZone(tripsADT tripsadt, char * zone_name){
    /*
        Que tengo que hacer:
            1-> Crear la zona con un malloc 
    */


    

}