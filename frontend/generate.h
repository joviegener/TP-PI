#ifndef GENERATE_H
#define GENERATE_H

#include "tripsadt.h"
#include "valerrorcodes.h"
#include "generate.h"
#include "gendefines.h"
#include "htmlTable.h"


/*
 * Genera los archivos de salida .csv y .html de todas las queries.
 * Recorre el TAD una sola vez por cada estructura (zonas de inicio, barrios
 * y medios de pago) y escribe en simultaneo la salida CSV y la HTML, de modo
 * que cada estructura se recorre una unica vez para ambos formatos.
 *
 * Retorna OK si se generaron todos los archivos, o el primer codigo de error
 * encontrado (por ejemplo si no se pudo crear alguno de los archivos).
 */
VALERRCODES generate_queries(tripsADT trips);

#endif