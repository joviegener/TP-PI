typedef tripsCDT * tripsADT;

/*

Como recorrer el archivo zonas (pre-queries)

-> GUARDAR LA ZONA
-> GUARDAR EL BARRIO

funciones principales que necesitamos en el tad (todas las funciones static que tengan que llamar estas funciones
                                                principales, las vemos despues a medida que escribimos el codigo):

-addZone    (para la implementacion inicial asumimos que no se repite ninguna zona en el archivo zones.csv.
            cuando terminemos el codigo podemos probar de asumir que nos van a dar zonas repetidas, lo cual llevaria
            a tener que chequear por cada zona si esta o no dentro del vector de zonas, con un bucle for sobre el arreglo
            de zonas.)
-addBorough (a diferencia de las zonas, los barrios si o si van a aparecer repetidos en zones.csv, por lo tanto vamos a 
            tener que recorrer para cada linea del csv el arreglo de barrios, para saber si el barrio que queremos agregar
            ya existe o no.)

DESPUES DE LOS ADD HAY QUE HACER UN QSORT (quicksort) EN CADA VECTOR (gemini sabe como hacerlo)

-freeZone
-freeBorough

-registerTripData (Esta funcion es super importante. Va a recorrer millones de lineas donde cada una representa un viaje
                   Esta funcion va a requerir hacer la busqueda binaria por los vectores ORDENADOS resultantes de addZone y addBorough
                   Y ademas actualizar todos los campos de cada zona_inicio, zona_fin, barrio, horas, etc, osea todos los datos que 
                   necesitan las queries)
        
Cuando registerTripData termine de recorrer el archivo csv de trips ya toda la informacion va a estar cargada en sus debidas estructuras
lista para que sean utilizadas por las queries.
*/

/*
Como se implementaria cada query

QUERY 1: CHECK

    -> Nos pide devolver la zona de inicio, zona de fin y total de trips entre esas dos zonas.
    
    -> registerTripData se va a encargar de actualizar el contador de viajes totales entre zona inicio y zona fin.
    
    cuando se llame a la funcion query1 que pertenece al tad, va recorriendo el vector de zonas inicio y los respectivos vectores
    de zonas fin y como ya va a estar ordenado el vector, lo unico que hace es poner secuencialmente la informacion
    de forma correcta en los archivos de salida.

QUERY 2: CHECK

    -> viaje mas largo, en millas, dentro de cada zona.

    En la estructura de zona inicio, vamos a tener un puntero que apunte a la zona fin que tenga distancia maxima.
    ->La funcion registerTripData va a comparar en cada iteracion (sobre el archivo de trips) el struct zona_fin con la distancia
    maxima con el struct zona_fin actual en la linea del csv. Si tienen las mismas millas, elegir el mas reciente
    
    cuando se llame a la funcion query2 va a recorrer de forma ordenada el vector de zonas de inicio y va a imprimir
    los datos correspondientes de la zona de inico y la zona de fin de mayor distancia que este guardada en el puntero.

QUERY 3:

    -> Promedios de montos de mierdas (leer la puta consigna me da paja escribir)

    En la estructura de zona inicio, vamos a tener un puntero al struct barrio donde pertence esa zona.
    ->La funcion registerTripData (por cada linea del csv) va a buscar (binary search) la zona de inicio en el vector de zonas_inicio
    y va a acceder al struct barrio que tiene guardado en un campo esa zona de inicio. Ahi, le carga los valores y promedios de las horas, 
    en el struct de horas dentro del struct barrio.

    cuando se llame a la query3, simplemente va a recorrer el array de barrios imprimiendo de forma ordenada (ya hecho por el qsort) metiendo
    los datos correspondientes en los archivos de salida.


QUERY 4:

    -> por cada metodo de pago, se calcula el promedio de viajes totales que iniciaron y 
    terminaron en la misma zona y que hayan usado ese metodo de pago.

    Luego de que la funcion registerTripData deje la informacion por cada metodo de pago, en el array_pagos,
    la query4 convierte este array_pagos en una lista ordenada de forma descendente por porcentaje y desempate por orden
    alfabetico del nombre del metodo de pago. Y luego recorre esta lista para poder imprimir de forma ordenada los datos
    en los archivos de salida.

*/