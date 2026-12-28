/*
 * Práctica 1 - Ejercicio 1.4: copia de arrays.
 *
 * CÓDIGO DE PARTIDA CON UN ERROR INTENCIONADO:
 * copyArray() hace "dst = src", que solo cambia el puntero local. No copia
 * los elementos. El ejercicio pide implementar la copia correcta.
 */

#include <stdio.h>

#define N 10

// function that prints on the standard output the contents of the array of v of size size
void imprimeArray(int v[],int size)
{
	int i;
	printf("-------------------\n");
	for (i=0;i<size;i++)
		printf("%d ",v[i]);
	printf("\n\n");
}

// function that copies the contents of a source array in a destination array
void copyArray(int src[],int dst[],int size)
{
 	/* ERROR: esto solo cambia el puntero local dst. No copia los elementos.
 	 * La versión correcta sería:
 	 *     for (int i = 0; i < size; i++) dst[i] = src[i];
 	 */
 	dst = src;
}


int main()
{
	int A[N] = {4,3,8,5,6,9,0,1,7,2};
	int B[N];

	copyArray(A,B,N);
	imprimeArray(B,N);
}
