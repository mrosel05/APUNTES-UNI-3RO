/*
 * Práctica 1 - Ejercicio 1.5: punteros y memoria dinámica.
 *
 * Muestra la pérdida de la referencia a un bloque de malloc() al reasignar
 * el puntero, y el posterior free() de una dirección que ya no es la
 * reservada.
 */

#include <stdio.h>
#include <stdlib.h>

int nelem;
int c;

int main(void)
{
	int *ptr;
	int i;

	c = 37;
	nelem = 127;
	ptr = (int*) malloc(nelem * sizeof(int));
	for (i=0; i < nelem; i++)
		ptr[i] = i;

	printf("ptr[0]= %d ptr[13]=%d \n", ptr[0], ptr[13]);

	ptr = &c;
	printf("ptr[0]= %d ptr[13]=%d \n", ptr[0], ptr[13]);

	free(ptr);

}

