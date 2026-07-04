#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_TEXTO 128;
typedef FILE * archivo;

typedef struct zone{
    int id;
    char * name;
}zone;

/*typedef struct barrio{

    char * barrio; 
    zone * zonasArr; //vector dinamico de zonas en el barrio indexadas por id.
    int zone_ammount;

}barrio;*/

int main(int argc, char * argv[]){

    //archivo de prueba para procesar los archivos csv.
    archivo arch = fopen(argv[1], "r");
    char * texto_linea[MAX_TEXTO];
    zone * zonas;

    char * delimDatos = ";"; //delimitador para los datos de cada linea del csv

    if(arch == NULL){
        printf("No se pudo abrir el archivo\n");
    }

    //recorrer el archivo de zonas completo hasta eof

    int i = 0; //indice para ir agregando zonas al array de zonas.
    
    while(!feof(arch)){
        fgets(texto, MAX_TEXTO, arch); //ya se detiene en \n
        
        char * token = strtok(texto, delimDatos);

        while (token != NULL) {
            
            //por cada token lo guardo en el vector de zonas por id.
            //el primer token es el id de la zona.
            //el segundo token el nombre de la zona
            //el tercer token el barrio de la zona.

        

            token = strtok(NULL, delimDatos);

        }
        
    }

    fclose(arch);

    return 0;
}