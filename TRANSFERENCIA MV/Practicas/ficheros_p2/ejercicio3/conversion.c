/*
 * Práctica 2 - Ejercicio 3D: conversión entre texto y binario.
 *
 * Uso: ./conversion [-i t|b] [-o t|b] <fichero_entrada> <fichero_salida>
 *   -i t|b  formato de entrada (texto por defecto)
 *   -o t|b  formato de salida (texto por defecto)
 * Los nombres "-" permiten usar stdin/stdout.
 */

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include "SimpleRecord.h"

#define MAX_RECORDS 3

/* Lee hasta MAX_RECORDS registros binarios.
 * Devuelve cuántos se han leído realmente (puede ser 0). */
int readbin(FILE* file, SimpleRecord srv[]){
    int cont = 0;
    while(cont < MAX_RECORDS && fread(&srv[cont], sizeof(SimpleRecord), 1, file) == 1)
        cont++;
    return cont;
}

/* Lee hasta MAX_RECORDS registros de texto con formato "id valor etiqueta".
 * Devuelve cuántos se han leído realmente. */
int readtext(FILE* file, SimpleRecord srv[]){
    char c[100];
    int cont = 0;
    /* %99s limita la lectura a 99 caracteres + '\0' y evita desbordar c[]. */
    while(cont < MAX_RECORDS &&
          fscanf(file, "%d %lf %99s", &srv[cont].id, &srv[cont].value, c) == 3){
        /* Copia segura: strncpy no escribe '\0' si la etiqueta es más larga,
         * así que lo añadimos nosotros y truncamos al tamaño del campo. */
        strncpy(srv[cont].label, c, LABEL_MAX_LEN);
        srv[cont].label[LABEL_MAX_LEN] = '\0';
        cont++;
    }
    return cont;
}

/* Escribe exactamente n registros en binario. */
int writebin(FILE* file, SimpleRecord srv[], int n){
    for(int i = 0; i < n; i++){
        if(fwrite(&srv[i], sizeof(SimpleRecord), 1, file) != 1){
            fprintf(stderr, "Unable to write on the file\n");
            exit(1);
        }
    }
    return 0;
}

/* Escribe exactamente n registros en texto. */
int writetext(FILE* file, SimpleRecord srv[], int n){
    for(int i = 0; i < n; i++){
        fprintf(file, "%d %.2f %s\n", srv[i].id, srv[i].value, srv[i].label);
    }
    return 0;
}

int main(int argc, char* argv[]){
    if(argc < 3){
        fprintf(stderr, "Usage: %s [-i t|b] [-o t|b] <file_name> <file_name> \n", argv[0]);
        exit(1);
    }

    int opt;
    char infile = 't', outfile = 't';
    while((opt = getopt(argc, argv, "i:o:")) != -1){
        /* optarg solo es válido en las opciones que llevan argumento. */
        if(optarg != NULL && optarg[0] != 'b' && optarg[0] != 't') {
            fprintf(stderr, "Non parseable element\n");
            exit(1);
        }
        switch (opt){
        case 'i': infile = optarg[0];
            break;
        case 'o': outfile = optarg[0];
            break;
        default:
            fprintf(stderr, "Usage: %s [-i t|b] [-o t|b] <in> <out>\n", argv[0]);
            exit(1);
        }
    }

    /* getopt() deja en optind el primer argumento que no es una opción.
     * Necesitamos dos: entrada y salida. Sin esta comprobación accederíamos
     * a argv[optind] fuera de rango. */
    if(argc - optind < 2){
        fprintf(stderr, "Usage: %s [-i t|b] [-o t|b] <in> <out>\n", argv[0]);
        exit(1);
    }

    FILE* in;
    if(strcmp(argv[optind], "-") == 0) {
        in = stdin;
    }
    else {
        if((in = fopen(argv[optind], "r")) == NULL){
            fprintf(stderr, "Unable to open the infile\n");
            exit(1);
        }
    }

    /* Inicializamos a cero: si el fichero tiene menos de 3 registros, el
     * resto no se escribe ni se imprime con basura. */
    SimpleRecord srv[MAX_RECORDS] = {{0}};
    int n = (infile == 't') ? readtext(in, srv) : readbin(in, srv);

    if(in != stdin) {
        fclose(in);
    }

    FILE* out;
    if(strcmp(argv[optind + 1], "-") == 0){
        out = stdout;
    }
    else{
        if((out = fopen(argv[optind + 1], "w")) == NULL){
            fprintf(stderr, "Unable to open the outfile\n");
            exit(1);
        }
    }
    if(outfile == 't') writetext(out, srv, n);
    else writebin(out, srv, n);

    if(out != stdout){
        fclose(out);
    }

    return 0;
}
