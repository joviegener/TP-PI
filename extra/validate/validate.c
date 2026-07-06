#include "validate.h" 
#include "format.h"

int validate_arguments(int argc, char * argv[]){ 
    /*
    Validaciones generales de parametros
    */
    if(argc > MAX_ARGS || argc < MIN_ARGS){
        printf("Error: Cantidad incorrecta de argumentos\n");
    }

    /*
    1) verificar que los dos primeros argumentos sean csv
    2) si hay mas de dos argumentos verificar que sean numeros enteros y positivos
    3) verificar que esos dos argumentos adicionales esten en orden correcto (el primero mas chico o igual que el segundo)
    */

    //para 1) usamos la funcion strstr
    


}