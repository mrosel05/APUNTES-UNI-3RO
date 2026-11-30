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
	sem_wait(empty);
	if(finish) return;
	sem_wait(lock);
	*buffer = servings;
	printf("[Cocinero %lu] Repongo %d raciones\n", (unsigned long) getpid(), servings);
	sem_post(lock);
	for(int i = 0; i < servings; i++) sem_post(full);
}

void cook(void){
	while(!finish) {
		putServingsInPot(M);
	}
}

void handler(int signo){
	finish = 1;
}

int main(int argc, char *argv[]){
	struct sigaction sa;
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

	int shd;
	if((shd = shm_open("/BUFFER", O_CREAT|O_RDWR, S_IRUSR|S_IWUSR)) < 0){
		perror("shm_open");
		exit (1);
	}
	ftruncate(shd, sizeof(int));
	buffer = (int*) mmap(NULL, sizeof(int), PROT_WRITE|PROT_READ, MAP_SHARED, shd, 0);
	*buffer = 0;

	empty = sem_open("/EMPTY", O_CREAT, 0700, 1);
	full = sem_open("/FULL", O_CREAT, 0700, 0);
	lock = sem_open("/LOCK", O_CREAT, 0700, 1);

	cook();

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
