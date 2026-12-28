/*
 * Práctica 1 - Ejercicio 1.2: herramienta make.
 *
 * Módulo con funciones trigonométricas en grados. Se compila por separado
 * y se enlaza con init.c mediante el makefile.
 */

#include <math.h>

double pi = M_PI;

double sinDegrees(double x) {
	double rad = (x*M_PI/180);
	return sin(rad);
}

double cosDegrees(double x) {
	double rad = (x*M_PI/180);
	return cos(rad);
}
