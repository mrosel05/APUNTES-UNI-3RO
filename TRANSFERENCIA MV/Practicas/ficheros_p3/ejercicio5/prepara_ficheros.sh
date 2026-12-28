#!/bin/bash
#
# Práctica 3 - Ejercicio 5: administración de ficheros y directorios.
#
# Uso: ./prepara_ficheros.sh <directorio>
#
# Crea (o vacía) el directorio indicado y genera:
#   subdir/    directorio
#   fichero1   fichero regular vacío
#   fichero2   fichero regular con 10 caracteres
#   enlaceS    enlace simbólico a fichero2
#   enlaceH    enlace duro a fichero2
# Después muestra los atributos de todo con stat.

if [ $# -ne 1 ]; then
    echo "Uso: $0 directorio"
    exit 1
fi

DIR="$1"

# Si el directorio existe, borramos todo su contenido, incluidos los
# ficheros ocultos (por eso no usamos simplemente "rm -rf *").
if [ -d "$DIR" ]; then
    find "$DIR" -mindepth 1 -delete
else
    mkdir -p "$DIR"
fi

cd "$DIR" || exit 1

mkdir subdir          # directorio vacío
touch fichero1        # fichero regular sin contenido
echo "0123456789" > fichero2   # 10 caracteres + '\n' = 11 bytes
ln -s fichero2 enlaceS         # enlace simbólico
ln fichero2 enlaceH            # enlace duro: comparte inodo con fichero2

# Muestra tamaño, bloques, inodo, enlaces, permisos y fechas de cada entrada.
stat *

#Preguntas:  
#
#1. Fichero1 ocupa 0 bloques con tamaño 0 y el fichero2 ocupa 8 bloques 
#   con tamaño 11.
#
#2. Subdir tiene un tamaño de 4096. Al ser un directorio tiene como mínimo
#   dos enlaces, "." y "..".
#
#3. EnlaceH y fichero2 comparten el inodo 530557. Como enlaceH es un enlace
#   duro del fichero2, apunta al mismo inodo que este. Por eso nos muestra el 
#   número de enlaces del inodo como 2. 
#
#4. Al hacer cat de ambos ficheros, se muestra el contenido del fichero2,
#   que contiene 0123456789. Al hacer diff de ambos, no se muestra nada. 
#   Al eliminar fichero2, enlaceH sigue funcionando bien. El inodo no se elimina
#   porque sigue en uso por él. En cambio, enlaceS, que accede al dato a través de 
#   fichero2, pierde la ruta y no funciona. 
#
#5. Se modifican las fechas de acceso, modificación y cambio. Con los flags
#   -a y -m de touch modificamos solo el acceso o la modificación, respectivamente.
#
#
#
#
#
#
#
#
#
