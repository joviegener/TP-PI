# Variables de compilación exigidas por la consigna
CC = gcc
CFLAGS = -pedantic -std=c23 -Wall -Wextra -fsanitize=address -g

# Flags para directorios de headers (-I)
# Se incluye frontend/validate para que puedas poner #include "validate.h" directamente
# Se incluye backend/ porque es obligatorio segun la consigna
INCLUDES = -I./frontend -I./frontend/validate -I./backend -I./frontend/settings -I./extra/ctablelib

# Archivos fuente actuales
# (Cuando agregues archivos al backend, deberás sumarlos aquí)
SOURCES = frontend/main.c frontend/validate/validate.c  backend/tripscdt.c frontend/readcsv.c extra/ctablelib/htmlTable.c frontend/generate.c frontend/generate.h

# Regla principal: genera ambos ejecutables pedidos
all: taxiNYC taxiCHI

# Genera el ejecutable para Nueva York
taxiNYC: $(SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) -DNYC $(SOURCES) -o taxiNYC

# Genera el ejecutable para Chicago
taxiCHI: $(SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) -DCHI $(SOURCES) -o taxiCHI

# Regla para limpiar los ejecutables
clean:
	rm -f taxiNYC taxiCHI
