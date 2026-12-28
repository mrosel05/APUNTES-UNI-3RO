/*
 * Práctica 1 - Ejercicio 2: depuración con gdb.
 *
 * CÓDIGO DE PARTIDA CON VARIOS ERRORES INTENCIONADOS. Este fichero se deja
 * sin corregir; los errores son:
 *   1) if (argc = 2)        -> debe ser ==
 *   2) atoi(argv[2])        -> el primer argumento es argv[1]
 *   3) total =+ arr[i]      -> debe ser += y total debe inicializarse a 0
 *   4) x += 2 dentro del if -> si x no es primo, el bucle no avanza
 * Además is_prime(2) devuelve 0, por lo que compute_primes se queda en x=2.
 *
 * Compilar para depurar: gcc -g -w -o primes primes.c -lm
 */

/**
 *  This program calculates the sum of the first n prime
 *  numbers. Optionally, it allows the user to provide as argument the
 *  value of n, which is 10 by default.
 */
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

/**
 * This function takes an array of integers and returns the sum of its n elements.
 */
int sum(int *arr, int n);

/**
 * This function fills an array with the first n prime numbers.
 */
void compute_primes(int* result, int n);

/**
 * This function returns 1 if the integer provided is a prime, 0 otherwise.
 */
int is_prime(int x);

int main(int argc, char **argv) {

  int n = 10; // by default the first 10 primes
  /* ERROR 1: "=" asigna, no compara; debería ser argc == 2.
   * ERROR 2: el primer argumento es argv[1], no argv[2].
   * El valor devuelto por atoi() tampoco se guarda en n. */
  if(argc = 2) {
    atoi(argv[2]);
  }
  int* primes = (int*)malloc(n*sizeof(int));
  compute_primes(primes, n);

  int s = sum(primes, n);
  printf("The sum of the first %d primes is %d\n", n, s);

  free(primes);
  return 0;
}

int sum(int *arr, int n) {
  int i;
  int total;          /* ERROR 3a: total no está inicializado. */
  for(i=0; i<n; i++) {
    total =+ arr[i];  /* ERROR 3b: "=+" asigna el valor positivo de arr[i];
                       * la suma correcta es total += arr[i]. */
  }
  return total;
}

void compute_primes(int* result, int n) {
  int i = 0;
  int x = 2;
  while(i < n) {
    if(is_prime(x)) {
      result[i] = x;
      i++;
      x += 2;
    }
    /* ERROR 4: x solo avanza si x es primo. Si x no es primo, el while
     * se queda repitiendo la misma comprobación para siempre.
     * Además is_prime(2) devuelve 0, así que el bucle ni siquiera empieza. */
  }
  return;
}

int is_prime(int x) {
  if(x % 2 == 0) {
    return 0;
  }
  for(int i=3; i<x; i+=2) {
    if(x % i == 0) {
      return 0;
    }
  }
  return 1;
}
