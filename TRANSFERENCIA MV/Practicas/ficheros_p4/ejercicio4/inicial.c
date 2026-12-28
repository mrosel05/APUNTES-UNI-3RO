/*
 * Práctica 4 - Ejercicio 4: escritura concurrente en un fichero.
 *
 * Este fichero resuelve la Cuestión B: el padre escribe "00000" antes de
 * cada hijo y el hijo escribe su número en la posición siguiente. La salida
 * esperada es:
 *   000001111100000222220000033333...0000099999
 *
 * Para la Cuestión A (sin sincronizar, cada proceso escribe en su propia
 * posición) la idea es que cada hijo calcule su offset como i*5 y escriba
 * allí, por ejemplo con pwrite() o abriendo el fichero y haciendo lseek().
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int main(void)
{
    int fd1,fd2,i,pos;
    char c;
    char buffer[6];

    fd1 = open("output.txt", O_CREAT | O_TRUNC | O_RDWR, S_IRUSR | S_IWUSR);
    for (i=1; i < 10; i++) {
        /* El padre deja 5 ceros y guarda dónde empieza el hueco del hijo. */
        write(fd1, "00000", 5);
        pos = lseek(fd1, 0, SEEK_CUR);
        if (fork() == 0) {
            /* Child */
            /* El hijo abre su propio descriptor y escribe en su hueco. */
            fd2 = open("output.txt", O_RDWR);
            sprintf(buffer, "%d", i*11111);
            lseek(fd2, pos, SEEK_SET);
            write(fd2, buffer, 5);
            close(fd2);
            exit(0);
        }
        /* Parent: salta el hueco reservado para el hijo. */
        lseek(fd1, 5, SEEK_CUR);
    }

	//wait for all childs to finish
    while (wait(NULL) != -1);

    /* Volvemos al principio para volcar el contenido a stdout. */
    lseek(fd1, 0, SEEK_SET);
    printf("File contents are:\n");
    while (read(fd1, &c, 1) > 0)
        printf("%c", (char) c);
    printf("\n");
    close(fd1);
    exit(0);
}
