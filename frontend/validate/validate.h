#ifndef VALIDATE_H
#define VALIDATE_H

#include "valerrorcodes.h"
#include "gendefines.h"

/*
    Funcion que imprime el mensaje de error correspondiente al codigo de error pasado como parametro, err.
*/
void print_error(VALERRCODES err);

/*
    Funcion que recibe la cantidad de argumentos pasados por linea de comando y valida que sea correcta. 
    Retorna OK si es correcta, INCORRECT_AMOUNT si no lo es.
*/
VALERRCODES validate_args_amount(int argc);
 
/*
    Funcion que recibe la cantidad de argumentos pasados por linea de comando, los argumentos y dos punteros a signed long.
    Valida dependiendo de la cantidad de argumentos pasados, si el anio de inicio y el anio de fin son validos (enteros positivos. En caso de haber un anio de inicio y un anio de fin, valida que el anio de inicio sea menor o igual al anio de fin).
    Retorna OK si son validos, INVALID_YEAR si un anio no lo es o INVALIDE_RANGE si el rango es invalido
    En caso de que sean validos, los anios se guardan en los punteros from_year_num y to_year_num. En caso de que no se pasen anios, se guardan en los punteros NO_YEAR_CODE (-1).
*/
VALERRCODES validate_year_gap(int argc, char * argv[], signed long *from_year_num, signed long *to_year_num);

#endif