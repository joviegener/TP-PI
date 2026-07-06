#include "tripsadt.h"

typedef enum {
    CREDIT_CARD = 0,
    CASH,
    DISPUTE,
    NO_CHARGE,
    FLEX_FARE,  /* Específico de NYC */
    MOBILE,     /* Específico de CHI */
    PRCARD,     /* Específico de CHI */
    CANT_MEDIOS /* Esta constante guardará el tamaño total del array (7) */
} MediosDePago;

struct datos_de_pago{
    char * name;
    int mismo_inicio_fin;
    int total_viajes;
	double porcentaje;
}
//array global donde voy a almacenar en cada medio de pago
//la cantidad de viajes que tuvieron la misma zona de inicio que de fin
//y la cantidad total de viajes.
struct datos_de_pago arr_pagos[CANT_MEDIOS];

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
	struct datos_horas * datos_horas_arr;
}

struct zona_fin_node{
	
	//identidicador y nombre de la zona de fin
	int id;
	char * name;
	
	//fecha y hora de inicio del viaje de zona_inicio a zona_fin
	struct fecha;
	struct hora;

	//datos cuantitativos de cada viaje
	double dist; //distancia en millas 
}

struct zona_inicio{
	int id;
	char * name;
	barrio * barrio_inicio; //puntero al barrio al que pertenece la zona de inicio
	zona_fin_node * arr_zonas_fin; 
}

typedef struct tripsCDT{

    struct zona_inicio * arr_zonas_inicio;
    struct barrio * barrio_arr;

    size_t zone_capacity;
    size_t zone_ammount;

    size_t barrio_capacity;
    size_t barrio_ammount;

}tripsCDT;

