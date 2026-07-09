#ifndef COMPARE_H
#define COMPARE_H

/* --- COMPARACIONES PARA QSORT (Doble Puntero) --- */

// Ordenar el vector principal por ID (usando strings)
int cmpZonaInicioIDQsort(const void * a, const void * b);

// Para Query 1 y 2: Ordenar el vector principal alfabéticamente al final
int cmpZonaInicioNombreQsort(const void * a, const void * b);

/* --- COMPARACIONES PARA BINARYSEARCH --- */

/**
 * cmpZonaIDBsearch: Compara el ID de una zona (struct) con un ID buscado (string).
 * Sirve tanto para validar pu_location_id como do_location_id en el vector principal.
 * 
 * @param elemento: Puntero a la estructura zona_inicio (casteado de void *)
 * @param targetID: El string del ID que estamos buscando (ej: "234" o "080201")
 */
int cmpZonaIDBsearch(const void * elemento, const char * targetID);

// Para tu inserción ordenada en arr_zonas_fin (alfabético por nombre)
int cmpZonaFinNombreBsearch(const void * elemento, const char * targetName);

// Para ordenar por orden alfabetico los barrios y para binary search
int cmpBarrioNombreBsearch(const void * elemento, const char * targetName);

int compare_pagos(const void * a, const void * b);