# Práctica 2 - Ejercicio 1.
# Compila show_file y permite limpiar los ficheros generados con "make clean".

CC = gcc
CFLAGS = -Wall -g

PROG = show_file
OBJECTS = $(PROG).o

all : $(PROG) 

$(PROG) : $(OBJECTS)
	gcc -g -o $(PROG) $(OBJECTS)
	
%.o : %.c 
	gcc -c $(CFLAGS) $< -o $@

clean :
	-rm -f $(OBJECTS) $(PROG) 
