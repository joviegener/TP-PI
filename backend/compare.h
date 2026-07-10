#ifndef COMPARE_H
#define COMPARE_H

// Ordenamientos (qsort)
static int cmpZonaInicioIDQsort(const void * a, const void * b);
static int cmpZonaInicioNombreQsort(const void * a, const void * b);

// Búsquedas (bsearch) - Todas deben recibir (const void *, const void *)
int cmpZonaIDBsearch(const void * elemento, const void * targetPtr);
int cmpZonaFinNombreBsearch(const void * elemento, const void * targetPtr);
static int cmpBarrioNombreBsearch(const void * elemento, const void * targetPtr);
static int compare_pagos(const void * a, const void * b);

#endif