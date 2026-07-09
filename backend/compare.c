#include "compare.h"

/* --- COMPARACIONES PARA QSORT (Doble Puntero) --- */

// Ordenar el vector principal por ID (usando strings)
int cmpZonaInicioIDQsort(const void * a, const void * b) {
    /* 
    Al ser strings, ya no podemos restar. Usamos strcmp.
    Recordamos que qsort pasa la dirección de la "cajita" (puntero a puntero).
    */
    const zona_inicio * const * ptrA = (const zona_inicio * const *)a;
    const zona_inicio * const * ptrB = (const zona_inicio * const *)b;
    
    // strcmp devuelve exactamente lo que qsort necesita (<0, 0, >0)
    return strcmp((*ptrA)->id, (*ptrB)->id);
}
// Para Query 1 y 2: Ordenar el vector principal alfabéticamente al final
int cmpZonaInicioNombreQsort(const void * a, const void * b) {
    const zona_inicio * const * ptrA = (const zona_inicio * const *)a;
    const zona_inicio * const * ptrB = (const zona_inicio * const *)b;
    return strcmp((*ptrA)->name, (*ptrB)->name);
}

/* --- COMPARACIONES PARA BINARYSEARCH --- */

/**
 * cmpZonaIDBsearch: Compara el ID de una zona (struct) con un ID buscado (string).
 * Sirve tanto para validar pu_location_id como do_location_id en el vector principal.
 * 
 * @param elemento: Puntero a la estructura zona_inicio (casteado de void *)
 * @param targetID: El string del ID que estamos buscando (ej: "234" o "080201")
 */
int cmpZonaIDBsearch(const void * elemento, const char * targetID) {
    const zona_inicio * zi = (const zona_inicio *)elemento;
    
    // Compara el string almacenado en la struct con el string del CSV
    return strcmp(zi->id, targetID);
}

// Para tu inserción ordenada en arr_zonas_fin (alfabético por nombre)
int cmpZonaFinNombreBsearch(const void * elemento, const char * targetName) {
    const zona_fin * zf = (const zona_fin *)elemento;
    return strcmp(zf->name, targetName);
}

// Para ordenar por orden alfabetico los barrios y para binary search
int cmpBarrioNombreBsearch(const void * elemento, const char * targetName) {
    const barrio * b = (const barrio *)elemento; 
    return strcmp(b->name, targetName);
}