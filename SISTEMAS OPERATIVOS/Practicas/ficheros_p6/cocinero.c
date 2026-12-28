/*
 * Práctica 6: el cocinero de la tribu de salvajes.
 *
 * Crea los recursos compartidos (memoria compartida y semáforos) y ejecuta
 * el bucle del cocinero. Captura SIGINT y SIGTERM para terminar y limpiar.
 *
 * Semáforos:
 *   empty -> vale 1 cuando el caldero está vacío y se puede reponer.
 *   full  -> cuenta las raciones disponibles.
 *   lock  -> protege el acceso a la variable *buffer.
 */

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h> 
#include <semaphore.h>
#include <signal.h>

#define M 10

int finish = 0;
int *buffer = NULL;

sem_t *empty;
sem_t *full;
sem_t *lock;


void putServingsInPot(int servings){
	/* empty actúa como testigo: solo un cocinero repone y solo cuando el
	 * caldero está vacío. Los salvajes lo liberan al consumir la última ración. */
	sem_wait(empty);
	if(finish) return;
	sem_wait(lock);
	*buffer = servings;
	printf("[Cocinero %lu] Repongo %d raciones\n", (unsigned long) getpid(), servings);
	sem_post(lock);
	/* Cada ración incrementa full; los salvajes hacen sem_wait(full). */
	for(int i = 0; i < servings; i++) sem_post(full);
}

void cook(void){
	while(!finish) {
		putServingsInPot(M);
	}
}

void handler(int signo){
	/* El manejador solo pone la bandera: hacer sem_post() aquí no es
	 * seguro. Si el cocinero estaba bloqueado en sem_wait(empty), la señal
	 * interrumpe la espera (EINTR) y la comprobación de finish permite salir. */
	finish = 1;
}

int main(int argc, char *argv[]){
	/* sigaction es más fiable que signal(): controlamos la máscara y los
	 * flags. sa_flags = 0 hace que las llamadas bloqueantes se interrumpan. */
	struct sigaction sa;
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

	int shd;
	/* Memoria compartida con nombre: la usan cocinero y salvajes. */
	if((shd = shm_open("/BUFFER", O_CREAT|O_RDWR, S_IRUSR|S_IWUSR)) < 0){
		perror("shm_open");
		exit (1);
	}
	ftruncate(shd, sizeof(int));
	buffer = (int*) mmap(NULL, sizeof(int), PROT_WRITE|PROT_READ, MAP_SHARED, shd, 0);
	*buffer = 0;

	/* Semáforos con nombre, visibles para los procesos salvajes. */
	empty = sem_open("/EMPTY", O_CREAT, 0700, 1);
	full = sem_open("/FULL", O_CREAT, 0700, 0);
	lock = sem_open("/LOCK", O_CREAT, 0700, 1);

	cook();

	/* Limpieza: desmapear, borrar los nombres y cerrar los semáforos. */
	munmap(buffer, sizeof(int));
	shm_unlink("/BUFFER");
	sem_close(empty);
	sem_close(full);
	sem_close(lock);
	sem_unlink("/EMPTY");
	sem_unlink("/FULL");
	sem_unlink("/LOCK");
	return 0;
}
