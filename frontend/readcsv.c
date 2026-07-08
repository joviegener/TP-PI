#include <stdio.h>
#include <stdlib.h>
#include "valerrorcodes.h"
#include "readcsv.h"

#define MAX_POR_LINEA 256 // versi lo agrandamos
#define DELIM ';'

// hago una funcion que verifica que sea un archivo que se peude abrir y que no esta vacio completamtne
static 
verifyFile (char * filename) {


}


readTrips (char * filename) {
    



}



readZones (char * filename) {
    FILE * fileCsv = fopen(filename, "r");

    // Retorno si no se pudo abrir
    if (fileCsv == NULL) {
        return COULD_NOT_OPEN;
    }

    // HAY QUE SALTEAR LA LINEA DE ENCABEZADO
    char * row = fgets(row, MAX_POR_LINEA, filename); // tengo que chequear que ya no sea fin de archivo

    // Tiene sentido continaur con la ejecucion si el archivo esta vacio?

    while(fgets(row, MAX_POR_LINEA, filename)) {
        // Despues hay que fijarse si usamos el id o no

        char * res = strtok(, DELIM);


    }

    int fclose(FILE * stream);
}