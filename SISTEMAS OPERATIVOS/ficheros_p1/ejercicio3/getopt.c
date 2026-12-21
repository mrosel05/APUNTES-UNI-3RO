/*
 * Práctica 1 - Ejercicio 3: procesado de opciones con getopt().
 *
 * Uso: ./getopt [-h] [-e] [-l longitud] titulo
 *   -h  muestra la ayuda
 *   -e  imprime pares en vez de impares
 *   -l  número de elementos de la secuencia
 * El título es obligatorio y se obtiene con argv[optind].
 */

#include <stdio.h>
#include <unistd.h> 
#include <stdlib.h> 
#include <string.h>
#include "defs.h"


char * progname;

/**
 * @brief  Print usage of the tool
 **/
void usage() {
	printf("Usage: %s [ options ] title \n",progname);
	printf("\n\toptions:\n");
	printf("\t\t-h: display this help message\n");
	printf("\t\t-e: print even numbers instead of odd  (default)\n");
	printf("\t\t-l length: length of the sequence to be printed\n");
	printf("\t\ttitle: name of the sequence to be printed\n");
}

/**
 * @brief  Prints a sequence of odd or even numbers in stdout
 *
 * @param length
 * @param type
 * @param title
 **/
void display_numbers ( int length, parity_t type, char * title) {
	
	int i,n;
	int first = (type == ODD )? 1 : 2;
	
	printf("Title: %s\n",title);
	for (i=0,n=first; i<length; i++,n+=2) {
		printf("%d ",n);
	}
	printf("\n");
}



int main(int argc, char *argv[])
{
	int  opt;
	struct options options;

	progname = argv[0];

	/* Valores por defecto: impares y longitud 10. */
	options.par_mode = ODD;
	options.length= 10;
	options.title = NULL;

	/* "hl:e": -h y -e no llevan argumento; -l sí lo lleva (los dos puntos).
	 * getopt() devuelve la letra de la opción o -1 cuando no quedan. */
	while((opt = getopt(argc, argv, "hl:e")) != -1) {
		switch(opt) {
		case 'h':
			usage();
			exit(0);
		case 'l':
			/* optarg apunta al texto que sigue a -l. strtol() lo convierte
			 * a entero y deja en "extra" el primer carácter no numérico.
			 * Si extra apunta al '\0', toda la cadena era un número. */
			char * num = optarg;
			char * extra;
			long int aux = strtol(num, &extra, 10);
			if (*extra == '\0') 
				options.length = aux;
			else{
				fprintf(stderr, "Invalid length\n");
				exit(EXIT_FAILURE);
			} 
			break;
		case 'e':
			options.par_mode = EVEN;
			break;
		default:
			exit(EXIT_FAILURE);
		}
	}

	/* getopt() deja en optind el índice del primer argumento que no es
	 * una opción. Ese argumento es el título obligatorio. */
	if (optind >= argc) {
		fprintf(stderr, "Invalid title\n");
		usage();
		exit(EXIT_FAILURE);
	}
	

	options.title = argv[optind];

    /* Call display_numbers */
	display_numbers (options.length, options.par_mode, options.title);
	return 0;
}
