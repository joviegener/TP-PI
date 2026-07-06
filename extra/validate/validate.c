#include <string.h>
#include "validate.h" 

ERRCODES validate_arguments(int argc, char * argv[]){ 
    /*
    Validaciones generales de parametros
    */
    if(argc > MAX_ARGS || argc < MIN_ARGS){
        return INCORRECT_AMMOUNT;
    }

    ERRCODES errc;
    /*
    1) verificar que los dos primeros argumentos sean csv --> devuelve error code NOT_CSV (DONE)
    2) si hay mas de dos argumentos verificar que sean numeros enteros y positivos -> INVALID_YEAR
    3) verificar que esos dos argumentos adicionales esten en orden correcto (el primero mas chico o igual que el segundo) --> INVALID_Y_ORDER  
    */

    //para 1) usamos la funcion strstr para validar si aparece .csv en la cadena
    if(validate_csv_path(argv[1]) != OK || validate_csv_path(argv[2]) != OK){
        return NOT_CSV;
    }



}   
ERRCODES validate_csv_path(char * path){

    int path_len = strlen(path);

    if(path_len < CSV_FILETYPE_LEN){
        //si la longuitud del path es menor a la longuitud .csv
        return NOT_CSV;
    }

    //calcula la posicion donde deberia estar la extension .csv
    int file_extension_pos = path_len - CSV_FILETYPE_LEN;
    if(strcmp(path + file_extension_pos, CSV_FILETYPE) == 0){

        return OK;
    }
    return NOT_CSV; //si strstr devuelve null es porque no encontro el patron CSV_FILETYPE

}