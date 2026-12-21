/*
 * Práctica 3 - Ejercicio 2: copia de enlaces simbólicos.
 *
 * Uso: ./copy2 <origen> <destino>
 * Con lstat() distingue fichero regular, enlace simbólico y otros tipos.
 * - Regular: copia el contenido.
 * - Enlace: crea otro enlace que apunta a la misma ruta.
 * - Otro tipo: muestra un error y termina.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

void copy(int fdi, int fdo){
	int n;
	char buf[512];
	while((n = read(fdi, &buf, 512)) > 0){
		if(write(fdo, &buf, n) != n){
			fprintf(stderr, "An error happened while writing\n");
			exit(1);
		}
	}
}

void copy_regular(char *orig, char *dest){
	int fdi, fdo;
	if((fdi = open(orig, O_RDONLY)) < 0 || (fdo = open(dest, O_CREAT | O_WRONLY | O_TRUNC, S_IRWXU)) < 0){
		fprintf(stderr, "Unable to open File\n");
		exit(1);
	}

	copy(fdi, fdo);

	close(fdi);
	close(fdo);
}

void copy_link(char *orig, char *dest){
	struct stat buffer;
	if(lstat(orig, &buffer) < 0){
		fprintf(stderr, "Unable to do lstat");
		exit(1);
	}

	int size = buffer.st_size + 1;
	char* route = (char*) malloc(size);
	if(route == NULL){
		fprintf(stderr, "Unable to allocate memory\n");
		exit(1);
	}

	/* readlink() no añade '\0'; guardamos cuántos bytes se copiaron. */
	ssize_t n = readlink(orig, route, size - 1);
	if(n < 0){
		perror("readlink");
		free(route);
		exit(1);
	}
	route[n] = '\0';

	if(symlink(route, dest) < 0){
		perror("symlink");
		free(route);
		exit(1);
	}

	free(route);
}

int main(int argc, char *argv[]){
	if(argc < 3){
		fprintf(stderr, "Usage %s <infile> <outfile>\n", argv[0]);
		exit(1);
	}

	struct stat buffer;
	if(lstat(argv[1], &buffer) < 0){
		fprintf(stderr, "Unable to do lstat");
		exit(1);
	}

	if((buffer.st_mode & S_IFMT) == S_IFLNK)
		copy_link(argv[1], argv[2]);
	else if((buffer.st_mode & S_IFMT) == S_IFREG) 
		copy_regular(argv[1], argv[2]);
	else{
		/* Ni fichero regular ni enlace simbólico: el enunciado pide
		 * avisar y terminar. */
		fprintf(stderr, "%s is not a regular file nor a symbolic link\n", argv[1]);
		exit(1);
	}
	
	return 0;
}

