/*
 * Práctica 6: los salvajes de la tribu.
 *
 * Uso: ./salvaje  (después de arrancar ./cocinero)
 * Abre la memoria compartida y los semáforos creados por el cocinero.
 * Cada salvaje come NUMITER veces: espera una ración, la consume y come.
 * Si el caldero se queda vacío, avisa al cocinero con sem_post(empty).
 */

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h> 
#include <fcntl.h> 
#include <semaphore.h>

#define NUMITER 3

int *buffer;
sem_t *full, *empty, *lock;

int getServingsFromPot(void){
	/* full cuenta las raciones disponibles: si vale 0, el salvaje se bloquea
	 * hasta que el cocinero reponga. */
	sem_wait(full);
	/* lock protege la lectura-modificación de *buffer. */
	sem_wait(lock);
	*buffer -= 1;
	printf("Salvaje %lu se sirve del caldero. Quedan %d\n", (unsigned long) getpid(), *buffer);
	if(*buffer == 0){
		printf("COCINERO, TENEMOS HAMBRE\n");
		/* Caldero vacío: despertamos al cocinero (sem_wait(empty)). */
		sem_post(empty);
	} 
	sem_post(lock);
	return 0;
}

void eat(void){
	unsigned long id = (unsigned long) getpid();
	printf("Savage %lu eating\n", id);
	/* rand() sin srand(): misma secuencia de tiempos en cada ejecución. */
	sleep(rand() % 5);
}

void savages(void){
	for(int i = 0; i < NUMITER; i++){
		getServingsFromPot();
		eat();
	} 
}

int main(int argc, char *argv[]){
	int shd;
	/* O_RDWR sin O_CREAT: la memoria ya debe existir (la crea el cocinero). */
	if((shd = shm_open("/BUFFER", O_RDWR, 0)) < 0){
		perror("Ejecuta primero al cocinero");
		exit (1);
	}
	buffer = (int*) mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED, shd, 0);

	/* Abrimos los semáforos ya creados; si no existen, SEM_FAILED. */
	if((empty = sem_open("/EMPTY", 0)) == SEM_FAILED ||
		(full = sem_open("/FULL", 0)) == SEM_FAILED ||
		(lock = sem_open("/LOCK", 0)) == SEM_FAILED){
			perror("Ejecuta primero al cocinero");
			exit(1);
	}

	savages();

	munmap(buffer, sizeof(int));
	sem_close(empty);
	sem_close(full);
	sem_close(lock);
	return 0;
}
