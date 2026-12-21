/*
 * Práctica 2 - Ejercicio 3A.1: escritura de registros en texto.
 *
 * Uso: ./write_records_text <fichero_salida>
 * Genera tres SimpleRecord y los escribe con fprintf() en formato:
 *   id valor etiqueta
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SimpleRecord.h"

int ids[] = {1, 0, 2};
double values[] = {3.10, 19.77, 7.42};
char* labels[] = {"Barcelona", "Madrid", "Valencia"};

int main(int argc, char* argv[]){
    SimpleRecord srv[3];
    for(int i = 0; i < 3; i++){
        srv[i].id = ids[i];
        srv[i].value = values[i];
        /* LABEL_MAX_LEN es el número máximo de caracteres SIN el '\0',
         * por eso la comparación correcta es <=. */
        if(strlen(labels[i]) <= LABEL_MAX_LEN)
            strcpy(srv[i].label, labels[i]);
        else
            srv[i].label[0] = '\0';
    }

    if(argc != 2){
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        exit(1);
    }

    FILE* file;
    if((file = fopen(argv[1], "w")) == NULL){
        fprintf(stderr, "Unable to open the file\n");
        exit(1);
    }

    for(int i = 0; i < 3; i++){
        /* %.2f: dos decimales sin separador de miles dependiente del locale. */
        fprintf(file, "%d %.2f %s\n", srv[i].id, srv[i].value, srv[i].label);
    }
    fclose(file);

    printf("La escritura ha finalizado correctamente\n");
    return 0;
}
