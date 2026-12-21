# Práctica 7 - Ejercicio 2: driver de caracteres chardev.
# obj-m indica a kbuild qué objeto debe convertir en módulo (.ko).
obj-m += chardev.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
