/*
 * Evaluación continua: comunicación y sincronización con hilos.
 *
 * Uso: ./ciclistas <N_ciclistas> <M_etapas>
 * Crea N hilos. Cada ciclista corre M etapas, pero ninguno empieza una
 * etapa nueva hasta que todos han terminado la anterior (barrera).
 *
 * Sincronización:
 *   - m protege ciclistasEsperando y etapaActual.
 *   - listos despierta a los ciclistas cuando cambia la etapa.
 *   - la condición "etapa == etapaActual" evita que un hilo que se
 *     despierta tarde se quede esperando en la barrera siguiente.
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>


int N, M;
int ciclistasEsperando = 0, etapaActual = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t listos = PTHREAD_COND_INITIALIZER;


void correr_etapa(int id, int etapa){
    printf("Ciclista %d recorre la etapa %d\n", id, etapa);
	/* Tiempo variable para que los hilos no terminen a la vez. */
	sleep((rand() % 3) + 1);
    printf("Ciclista %d acabó la etapa %d\n", id, etapa);
}

void esperar_fin_de_etapa(int etapa){
    pthread_mutex_lock(&m);
    /* Cada ciclista anota que ha terminado su etapa. */
    ciclistasEsperando++;

    /* Espera hasta que hayan llegado todos (barrera) o hasta que la etapa
     * ya haya avanzado (un hilo que se despertó tarde no debe esperar otra vez). */
    while(ciclistasEsperando < N && etapa == etapaActual)
        pthread_cond_wait(&listos, &m);

    /* El último en llegar reinicia el contador, avanza la etapa y despierta
     * a todos los que estaban esperando. */
    if(ciclistasEsperando == N){
        ciclistasEsperando = 0;
        etapaActual++;
        pthread_cond_broadcast(&listos);
    } 

    pthread_mutex_unlock(&m);
}


void* ciclista(void* arg) {
    int id = *(int*)arg;
    for (int etapa = 0; etapa < M; etapa++) {
        correr_etapa(id, etapa);
        esperar_fin_de_etapa(etapa);
    }
    return NULL;
}


int main(int argc, char* argv[]){
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <N_ciclistas> <M_etapas>\n", argv[0]);
        return 1;
    }

    N = atoi(argv[1]);
    M = atoi(argv[2]);
    if (N <= 0 || M < 0) {
        fprintf(stderr, "Error: N debe ser > 0 y M >= 0\n");
        return 1;
    }

    pthread_t *hilos = malloc(sizeof(pthread_t) * N);
    int *ids = malloc(sizeof(int) * N);
    if (hilos == NULL || ids == NULL) {
        perror("malloc");
        free(hilos);
        free(ids);
        return 1;
    }

    for (int i = 0; i < N; i++) {
        /* ids[i] es estable: cada hilo recibe la dirección de su entero. */
        ids[i] = i;
        if (pthread_create(&hilos[i], NULL, ciclista, &ids[i]) != 0) {
            perror("pthread_create");
            free(ids);
            free(hilos);
            return 1;
        }
    }

    for (int i = 0; i < N; i++) {
        if (pthread_join(hilos[i], NULL) != 0) {
            perror("pthread_join");
        }
    }

    free(ids);
    free(hilos);
    pthread_mutex_destroy(&m);
    pthread_cond_destroy(&listos);
    return 0;
}