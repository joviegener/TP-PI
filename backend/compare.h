#ifndef COMPARE_H
#define COMPARE_H

/*  Para el qsort (Solo utilizado para zonas_inicio al final de zones.csv).
    Compara dos elementos del arreglo pasados por referencia por qsort (barrio **).
 */
int cmpZonaInicioQsort(const void * a, const void * b);


//criterio de comparacion de binary search para zonas de inicio
int cmpZonaInicioBsearch(const void * elemento, const char * target);


// Criterio de comparacion para la binary search de barrios
int cmpBarrioBsearch(const void * elemento, const char * target);

//criterio de comparacion de binary search para zonas de fin
int cmpZonaFinBsearch(const void * elemento, const char * target) ;

#endif 