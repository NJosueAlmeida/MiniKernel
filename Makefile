# 1. Variables para el compilador, flags y librerías necesarias
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -O2
LIBS = -lpthread
TARGET = minikernel

# 2. Encontrar archivos .c y generar nombres de archivos .o correspondientes
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

# 3. Regla para compilar el ejecutable a partir de los archivos .o
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LIBS)

# 4. Regla para compilar cada archivo .c a .o
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# 5. Limpieza de archivos .o y el ejecutable
clean:
	rm -f src/*.o $(TARGET)

.PHONY: all clean