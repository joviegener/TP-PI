#include "compare.h"

int cmpZonaInicioQsort(const void * a, const void * b) {
    /*
    a es la dirección de memoria de la "caja" dentro del arreglo (arr_zonas_inicio[i]).
    ptrA es esa misma dirección, pero ahora el compilador sabe que es un doble puntero.
    (*ptrA) significa: "ir a esa caja del arreglo y sacar lo que hay adentro". 
    Lo que hay adentro es el puntero  (zona_inicio*) devuelto originalmente por malloc.
    (*ptrA)->name significa: "ahora que se tiene el puntero real a la estructura, acceder a su campo name".
    */
    const zona_inicio * const * ptrA = (const zona_inicio * const *)a;
    const zona_inicio * const * ptrB = (const zona_inicio * const *)b;
    /*
    Los casteos los hacemos para indicar que esos punteros genericos que recibimos, 
    son un puntero a un puntero.
    
    Notas para entenderlo bien yo: 
        ptrA = ¿Dónde está la caja en el vector? (direccion dentro del vector del puntero a struct)
        *ptrA = ¿Qué hay dentro de la caja? (La dirección del struct, osea el puntero a struct).
        (*ptrA)->... = Ir a esa dirección del struct y leer el dato.
    */
    return strcmp((*ptrA)->name, (*ptrB)->name);
}   

// Criterio de comparacion para la binary search de barrios
int cmpBarrioBsearch(const void * elemento, const char * target) {
    const barrio * b = (const barrio *)elemento; 
    return strcmp(b->name, target);
}

//criterio de comparacion de binary search para zonas de fin
int cmpZonaFinBsearch(const void * elemento, const char * target) {
    const zona_fin * zf = (const zona_fin *)elemento;
    return strcmp(zf->name, target);
}

//criterio de comparacion de binary search para zonas de inicio
int cmpZonaFinBsearch(const void * elemento, const char * target) {
    const zona_inicio * zi = (const zona_inicio *)elemento; 
    return strcmp(zi->name, target);
}