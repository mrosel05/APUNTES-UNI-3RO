/*
 * Práctica 2 - Ejercicio 3B.2: lectura de registros en binario.
 *
 * Uso: ./read_records_bin <fichero_entrada>
 * Lee cada SimpleRecord con fread() y muestra sus campos.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SimpleRecord.h"

int main(int argc, char* argv[]){
    if(argc != 2){
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        exit(1);
    }

    FILE* file;
    if((file = fopen(argv[1], "r")) == NULL){
        fprintf(stderr, "Unable to open the file\n");
        exit(1);
    }

    SimpleRecord srv[3] = {{0}};
    int cont = 0;
    while(cont < 3 && fread(&srv[cont], sizeof(SimpleRecord), 1, file) == 1){
        cont++;
    }

    /* Imprimimos solo los registros leídos, no siempre 3. */
    for(int i = 0; i < cont; i++){
        printf("ID:%d, Valor: %.2f, Etiqueta: '%s'\n",
               srv[i].id, srv[i].value, srv[i].label);
    }
    fclose(file);
    return 0;
}
