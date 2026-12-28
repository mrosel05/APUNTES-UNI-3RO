/*
 * Práctica 2 - Ejercicio 3A.2: lectura de registros en texto.
 *
 * Uso: ./read_records_text <fichero_entrada>
 * Lee los registros con fscanf() y muestra cada campo por pantalla.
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
    char c[100];
    int cont = 0;
    /* %99s evita desbordar c[]; el bucle guarda cuántos registros
     * se han leído realmente en cont. */
    while(cont < 3 &&
          fscanf(file, "%d %lf %99s", &srv[cont].id, &srv[cont].value, c) == 3){
        strncpy(srv[cont].label, c, LABEL_MAX_LEN);
        srv[cont].label[LABEL_MAX_LEN] = '\0';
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
