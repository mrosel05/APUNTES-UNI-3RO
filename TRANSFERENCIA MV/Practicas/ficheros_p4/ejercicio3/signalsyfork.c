/*
 * Práctica 4 - Ejercicio 3: manejo de señales.
 *
 * Uso: ./signalsyfork <comando> [argumentos...]
 * El hijo ejecuta el comando con execvp(). El padre programa una alarma de
 * 5 segundos; cuando llega SIGALRM, el manejador envía SIGKILL al hijo.
 * Después espera al hijo y muestra si terminó normalmente o por señal.
 * También ignora SIGINT.
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

int pid_hijo;

/*Manejador de SIGALRM: se ejecuta a los 5 segundos y mata al hijo */
void manejador(int sig){
	kill(pid_hijo, SIGKILL);
}

int main(int argc, char **argv){
	if(argc < 2){
		fprintf(stderr, "Usage %s command", argv[0]);
		exit(1);
	}

	pid_hijo = fork();


	if(pid_hijo == 0){ //hijo
		/* execvp() recibe el vector de argumentos a partir de argv[1]. */
		execvp(argv[1], &argv[1]);

		/* Solo se llega aquí si execvp() falla. */
		perror("execvp");
		exit(1);
	}

	/* El padre ignora Ctrl+C mientras controla al hijo con la alarma. */
	signal(SIGINT, SIG_IGN);

	/* sigaction() es más portable y controlable que signal(). */
	struct sigaction sa;
	sa.sa_handler = manejador;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sigaction(SIGALRM, &sa, NULL);

	/* SIGALRM llegará dentro de 5 segundos. */
	alarm(5);

	int status;
	int ret = waitpid(pid_hijo, &status, 0);

	/* WIFEXITED: terminó por sí mismo; WIFSIGNALED: lo mató una señal. */
	if (WIFEXITED(status))
    	printf("El hijo terminó normalmente con código %d\n",WEXITSTATUS(status));
	if (WIFSIGNALED(status)) 
		printf("El hijo terminó por la señal %d\n",WTERMSIG(status));
	return 0;
}
