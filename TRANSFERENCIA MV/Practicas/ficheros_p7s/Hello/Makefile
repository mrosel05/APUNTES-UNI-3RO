# Práctica 7 - Ejercicio 1: módulo hello.
# obj-m indica a kbuild qué objeto debe convertir en módulo (.ko).
obj-m += hello.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
