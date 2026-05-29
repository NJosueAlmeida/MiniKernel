# 1. VARIABLES DE CONFIGURACIÓN
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -O2
LIBS = -lpthread
TARGET = minikernel

# 2. ENCONTRAR TODOS LOS ARCHIVOS .C AUTOMÁTICAMENTE
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

# 3. REGLA PRINCIPAL (Lo que pasa cuando escribes 'make')
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LIBS)

# 4. REGLA PARA COMPILAR CADA ARCHIVO .C EN UN .O INTERMEDIO
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# 5. LIMPIEZA (Para borrar ejecutables y archivos basura)
clean:
	rm -f src/*.o $(TARGET)

.PHONY: all clean