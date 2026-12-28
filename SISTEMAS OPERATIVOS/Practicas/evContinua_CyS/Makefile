# Evaluación continua.
# Compila ciclistas con pthreads y sin optimizaciones (-O0).

CC = gcc
CFLAGS = -O0 -g -pthread
LDFLAGS = -O0 -g -pthread

all: ciclistas

%.o: %.c Makefile
	$(CC) $(CFLAGS) -c -o $@ $<

ciclistas: ciclistas.o
	$(CC) $(LDFLAGS) -o $@ $<

.PHONY: clean all


clean:
	-rm ciclistas ciclistas.o
