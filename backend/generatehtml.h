#ifndef HTML_h
#define HTML_h

#include "tripsadt.h"
#include "../frontend/settings/valerrorcodes.h"

/* 
    Crea un HTML para todas las queries pedidas. Retorna OK en caso de lograrlo o el primer error encontrado
*/

VALERRCODES get_html_queries(tripsADT trips);

#endif