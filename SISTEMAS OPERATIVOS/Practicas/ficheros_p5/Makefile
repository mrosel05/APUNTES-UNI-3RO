# Práctica 5.
# Compila disco con pthreads y sin optimizaciones (-O0) para facilitar
# la depuración de la sincronización.

CC = gcc
CFLAGS = -O0 -g -pthread
LDFLAGS = -O0 -g -pthread

all: disco

%.o: %.c Makefile
	$(CC) $(CFLAGS) -c -o $@ $<

disco: disco.o
	$(CC) $(LDFLAGS) -o $@ $<

.PHONY: clean all


clean:
	-rm disco disco.o
