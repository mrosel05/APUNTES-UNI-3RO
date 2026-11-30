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
	sem_wait(full);
	sem_wait(lock);
	*buffer -= 1;
	printf("Salvaje %lu se sirve del caldero. Quedan %d\n", (unsigned long) getpid(), *buffer);
	if(*buffer == 0){
		printf("COCINERO, TENEMOS HAMBRE\n");
		sem_post(empty);
	} 
	sem_post(lock);
	return 0;
}

void eat(void){
	unsigned long id = (unsigned long) getpid();
	printf("Savage %lu eating\n", id);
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
	if((shd = shm_open("/BUFFER", O_RDWR, 0)) < 0){
		perror("Ejecuta primero al cocinero");
		exit (1);
	}
	buffer = (int*) mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED, shd, 0);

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
