# Práctica 3 - Ejercicio 4.
# Regla genérica: compila todos los .c del directorio y limpia con make clean.

SRC = $(wildcard *.c)
TARGETS = $(SRC:%.c=%)

CC = gcc
CFLAGS = -g -O0
LDFLAGS = -pthread
LIBS = 

all: $(TARGETS)

%.o: %.c Makefile
	$(CC) $(CFLAGS) -c -o $@ $<

$(TARGETS): %: %.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

.PHONY: clean

clean:
	-rm $(TARGETS) $(SRC:%.c=%.o)

