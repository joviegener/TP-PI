#include <stdio.h>
#include <stdlib.h>
#include "readcsv.h"
#include "validate.h"
//Usar la flag  -I en gcc para indicar en que path estan los archivos a incluir

int main(int argc, char * argv[]){


    errorc = validate_arguments(argc, argv);
    if(errorc == INCORRECT_AMMOUNT){
        printf("Error: Cantidad incorrecta de argumentos\n");
        return errorc;
    }

    else if(errorc == NOT_CSV){
        printf("Error: los archivos no tienen formato .csv\n");
    }
    

    



    return 0;
}