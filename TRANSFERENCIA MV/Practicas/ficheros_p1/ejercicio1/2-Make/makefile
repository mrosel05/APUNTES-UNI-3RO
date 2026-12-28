# Práctica 1 - Ejercicio 1.2: herramienta make.
# 
# Variables:
#   CC, CFLAGS, LIBS
# Objetivos:
#   all    -> construye el ejecutable "prueba"
#   %.o    -> regla genérica de compilación
#   clean  -> elimina objetos y ejecutable (marcado .PHONY)

CC = gcc
CFLAGS = -Wall -g
#LIBS = -lm

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

all : auxiliar.o init.o auxiliar.h
	gcc $(CFLAGS) -o prueba auxiliar.o init.o $(LIBS)

.PHONY: clean

clean:
	-rm *.o prueba
