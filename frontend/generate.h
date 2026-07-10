#ifndef GENERATE_H
#define GENERATE_H

#include "tripsadt.h"
#include "valerrorcodes.h"
#include "generate.h"
#include "gendefines.h"
#include "htmlTable.h"


/*
 * Genera todos los archivos en formatos HTML y CSV para todas las querys
 * usando a información procesada en el TAD
 * Recibe trips, un puntero al TAD 
 * Retorna OK si todos los archivos fueron creados correctamente, ó
 * en caso de fallo el código de error específico
 */
VALERRCODES generate_queries(tripsADT trips);

#endif