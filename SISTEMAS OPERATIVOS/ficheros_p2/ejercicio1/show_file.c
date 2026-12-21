/*
 * Práctica 2 - Ejercicio 1: lectura y escritura byte a byte.
 *
 * Uso: ./show_file <fichero>
 * Abre el fichero, lee un byte con fread() y lo escribe en stdout con
 * fwrite(). Sustituye la versión original basada en getc()/putc().
 */

#include <stdio.h>
#include <stdlib.h>
#include <err.h>

int main(int argc, char* argv[]) {
	FILE* file=NULL;
	unsigned char c;
	int ret;

	if (argc!=2) {
		fprintf(stderr,"Usage: %s <file_name>\n",argv[0]);
		exit(1);
	}

	/* Open file */
	if ((file = fopen(argv[1], "r")) == NULL)
		err(2,"The input file %s could not be opened",argv[1]);

	//cambiamos getc x fread().
	/* Read file byte by byte */

	while (fread(&c, 1, 1, file) != 0) {
		/* Print byte to stdout */
		ret=fwrite(&c, 1, 1, stdout);

		if (ret==0){
			fclose(file);
			err(3,"fwrite() failed!!");
		}
	}

	fclose(file);
	return 0;
}
