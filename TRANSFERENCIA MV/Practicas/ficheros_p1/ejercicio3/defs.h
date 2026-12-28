/*
 * Práctica 1 - Ejercicio 3: tipos y opciones del programa getopt.
 */

/**
 * Output modes supported by the program
 */
typedef enum {
	ODD,
	EVEN,
} parity_t;

/**
 * Structure to hold the "variables" associated with
 * command-line options
 */
struct options {
	char* title;
	parity_t par_mode;
	int length;
};
