/*
 * Práctica 1 - Ejercicio 1.3: tamaño de variables, arrays y punteros.
 *
 * CÓDIGO DE PARTIDA CON UN ERROR INTENCIONADO:
 *   int array2[a];
 * no compila porque el tamaño de un array global debe ser una expresión
 * constante; "a" es una variable. El ejercicio pide detectarlo y corregirlo.
 *
 * Si se corrige, compilar con: gcc -g -Wall main2.c -o main2
 */

#include <stdio.h>


#define ARRAY_SIZE  10

int a = 7;
unsigned long b = 8;
short c;
char x;
char* pc;

int array1[ARRAY_SIZE];
/* ERROR: "a" es una variable, no una constante. El tamaño de un array
 * global debe conocerse en tiempo de compilación. Por eso este fichero
 * no compila tal cual.
 */
int array2[a];

char* str1    = "STRING OF CHARACTERS";
char str2[]   = "STRING OF CHARACTERS";
int main()
{
	pc = &x;
	a = 16;
	printf("Address of a: %p Size: %lu \n",&a,sizeof(a));
	printf("Address of b: %p Size: %lu \n",&b,sizeof(b));
	printf("Address of c: %p Size: %lu \n",&c,sizeof(c));
	printf("Address of x: %p Size: %lu \n",&x,sizeof(x));
	printf("Address of pc: %p Address pointed by pc: %p Size: %lu \n",
			&pc, pc, sizeof(pc));
	printf("Address of array: %p Addres of elemnt 0: %p Size of the array: %lu \n",
			array1, &array1[0], sizeof(array1));
	printf("Address of str1: %p Address pointed by it: %p Size: %lu \n",
			&str1, str1, sizeof(str1));
	printf("Address of str2: %p Address pointed by it: %p Size: %lu \n",
			&str2, str2, sizeof(str2));
    return 0;
}
