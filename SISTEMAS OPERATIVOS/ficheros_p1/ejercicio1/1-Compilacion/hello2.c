/*
 * Práctica 1 - Ejercicio 1.1: etapas de compilación.
 *
 * Demuestra el efecto del preprocesador (#include y #define min) y de las
 * distintas etapas de compilación.
 *
 * Compilar:        gcc hello2.c -o hello2
 * Preprocesar:     gcc -E hello2.c > hello2.i
 * Guardar etapas:  gcc --save-temps hello2.c
 */

#include <stdio.h>

#define N 5

/* Macro: el preprocesador sustituye min(a,b) por la expresión completa.
 * No hay llamada a función; por eso en hello2.i ya no aparece "min".
 */
#define min(x,y) ( (x<y)?x:y )
int a = 7;
int b = 9;
int main() {

 char* cad = "Hello world";
 int i;

 for (i=0;i<N;i++) {
   printf("%s \t a= %d b= %d\n",cad,a,b);
   a++;
   a = min(a,b);
 }
 return 0;
}
