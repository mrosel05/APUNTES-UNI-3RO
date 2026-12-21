# Práctica 7 - Ejercicio 3: buffer de 512 bytes como driver de caracteres.
# obj-m indica a kbuild qué objeto debe convertir en módulo (.ko).
obj-m += buffermod.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
