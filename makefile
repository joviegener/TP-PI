# Variables de compilacion exigidas por la consigna
CC = gcc
CFLAGS = -pedantic -std=c23 -Wall -Wextra -fsanitize=address -g

# Flags para directorios de headers (-I)
# Se incluye frontend/validate para que puedas poner #include "validate.h" directamente
# Se incluye backend/ porque es obligatorio segun la consigna
INCLUDES = -I./frontend -I./frontend/validate -I./backend -I./frontend/settings -I./extra/ctablelib

# Archivos fuente actuales
SOURCES = frontend/main.c frontend/validate/validate.c backend/tripsadt.c frontend/readcsv.c extra/ctablelib/htmlTable.c frontend/generate.c
# Genera ambos ejecutables pedidos
all: taxiNYC taxiCHI

# Genera el ejecutable para Nueva York
taxiNYC: $(SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) -DNYC $(SOURCES) -o taxiNYC

# Genera el ejecutable para Chicago
taxiCHI: $(SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) -DCHI $(SOURCES) -o taxiCHI

# Para limpiar los ejecutables
clean:
	rm -f taxiNYC taxiCHI