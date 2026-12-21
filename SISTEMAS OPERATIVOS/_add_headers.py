from pathlib import Path

headers = {}

def c(path, text):
    headers[Path(path)] = "/*\n" + text.strip("\n") + "\n */\n\n"

def m(path, text):
    headers[Path(path)] = "# " + text.strip("\n").replace("\n", "\n# ") + "\n\n"

# ---------------- P1 ----------------
c("ficheros_p1/ejercicio1/1-Compilacion/hello2.c", """
 * Práctica 1 - Ejercicio 1.1: etapas de compilación.
 *
 * Demuestra el efecto del preprocesador (#include y #define min) y de las
 * distintas etapas de compilación.
 *
 * Compilar:        gcc hello2.c -o hello2
 * Preprocesar:     gcc -E hello2.c > hello2.i
 * Guardar etapas:  gcc --save-temps hello2.c
""")
c("ficheros_p1/ejercicio1/2-Make/auxiliar.c", """
 * Práctica 1 - Ejercicio 1.2: herramienta make.
 *
 * Módulo con funciones trigonométricas en grados. Se compila por separado
 * y se enlaza con init.c mediante el makefile.
""")
c("ficheros_p1/ejercicio1/2-Make/auxiliar.h", """
 * Práctica 1 - Ejercicio 1.2: herramienta make.
 *
 * Declaraciones de las funciones implementadas en auxiliar.c.
""")
c("ficheros_p1/ejercicio1/2-Make/init.c", """
 * Práctica 1 - Ejercicio 1.2: herramienta make.
 *
 * Programa principal del proyecto. Usa auxiliar.c y la variable global pi.
 * Compilar con: make
 * Limpiar con:  make clean
 *
 * Nota: en el makefile, LIBS = -lm está comentado a propósito en el
 * enunciado para observar el error de enlazado.
""")
m("ficheros_p1/ejercicio1/2-Make/makefile", """
Práctica 1 - Ejercicio 1.2: herramienta make.

Variables:
  CC, CFLAGS, LIBS
Objetivos:
  all    -> construye el ejecutable "prueba"
  %.o    -> regla genérica de compilación
  clean  -> elimina objetos y ejecutable (marcado .PHONY)
""")
c("ficheros_p1/ejercicio1/3-Tams/main1.c", """
 * Práctica 1 - Ejercicio 1.3: tamaño de variables y printf.
 *
 * Muestra cómo un mismo byte se interpreta de forma distinta según el
 * modificador de formato (%d, %c) y el tamaño de los tipos básicos.
""")
c("ficheros_p1/ejercicio1/3-Tams/main2.c", """
 * Práctica 1 - Ejercicio 1.3: tamaño de variables, arrays y punteros.
 *
 * CÓDIGO DE PARTIDA CON UN ERROR INTENCIONADO:
 *   int array2[a];
 * no compila porque el tamaño de un array global debe ser una expresión
 * constante; "a" es una variable. El ejercicio pide detectarlo y corregirlo.
 *
 * Si se corrige, compilar con: gcc -g -Wall main2.c -o main2
""")
c("ficheros_p1/ejercicio1/4-Arrays/array1.c", """
 * Práctica 1 - Ejercicio 1.4: arrays como parámetros.
 *
 * Muestra que un array pasado a una función se convierte en un puntero:
 * sizeof() dentro de la función devuelve el tamaño del puntero, no el del
 * array original. Por eso init_array necesita el parámetro size.
""")
c("ficheros_p1/ejercicio1/4-Arrays/array2.c", """
 * Práctica 1 - Ejercicio 1.4: copia de arrays.
 *
 * CÓDIGO DE PARTIDA CON UN ERROR INTENCIONADO:
 * copyArray() hace "dst = src", que solo cambia el puntero local. No copia
 * los elementos. El ejercicio pide implementar la copia correcta.
""")
c("ficheros_p1/ejercicio1/5-punteros/punteros1.c", """
 * Práctica 1 - Ejercicio 1.5: punteros.
 *
 * Muestra los operadores *, & y la diferencia entre la dirección de un
 * puntero y la dirección a la que apunta. Incluye un acceso a una dirección
 * arbitraria que provoca un error en tiempo de ejecución.
""")
c("ficheros_p1/ejercicio1/5-punteros/punteros2.c", """
 * Práctica 1 - Ejercicio 1.5: punteros y memoria dinámica.
 *
 * Muestra malloc(), el acceso mediante índice y mediante aritmética de
 * punteros, y un uso de memoria después de free().
""")
c("ficheros_p1/ejercicio1/5-punteros/punteros3.c", """
 * Práctica 1 - Ejercicio 1.5: punteros y memoria dinámica.
 *
 * Muestra la pérdida de la referencia a un bloque de malloc() al reasignar
 * el puntero, y el posterior free() de una dirección que ya no es la
 * reservada.
""")
c("ficheros_p1/ejercicio1/6-Funciones/arg1.c", """
 * Práctica 1 - Ejercicio 1.6: paso de parámetros por valor.
 *
 * Las estructuras se pasan por valor: sumC modifica su copia local de "a"
 * y no la variable xc de main.
""")
c("ficheros_p1/ejercicio1/6-Funciones/arg2.c", """
 * Práctica 1 - Ejercicio 1.6: paso de parámetros por referencia.
 *
 * CÓDIGO DE PARTIDA CON UN ERROR INTENCIONADO:
 * sumC() devuelve &r, la dirección de una variable local. Al terminar la
 * función esa zona de pila deja de ser válida (puntero colgante).
 * El ejercicio pide corregirlo para que zc sea correcto.
""")
c("ficheros_p1/ejercicio1/7-Strings/strings1.c", """
 * Práctica 1 - Ejercicio 1.7: cadenas de caracteres.
 *
 * Muestra arrays de char, punteros a char, strlen() y sizeof(). Contiene
 * errores intencionados (por ejemplo, usar msg sin inicializar) que el
 * enunciado pide localizar y comentar.
""")
c("ficheros_p1/ejercicio1/7-Strings/strings2.c", """
 * Práctica 1 - Ejercicio 1.7: copia y modificación de cadenas.
 *
 * Muestra por qué "dst = org" no copia una cadena, cómo hacer que un
 * puntero apunte a otra cadena y una función que pasa a mayúsculas.
""")
c("ficheros_p1/ejercicio2/primes.c", """
 * Práctica 1 - Ejercicio 2: depuración con gdb.
 *
 * CÓDIGO DE PARTIDA CON VARIOS ERRORES INTENCIONADOS. Este fichero se deja
 * sin corregir; los errores son:
 *   1) if (argc = 2)        -> debe ser ==
 *   2) atoi(argv[2])        -> el primer argumento es argv[1]
 *   3) total =+ arr[i]      -> debe ser += y total debe inicializarse a 0
 *   4) x += 2 dentro del if -> si x no es primo, el bucle no avanza
 * Además is_prime(2) devuelve 0, por lo que compute_primes se queda en x=2.
 *
 * Compilar para depurar: gcc -g -w -o primes primes.c -lm
""")
c("ficheros_p1/ejercicio3/getopt.c", """
 * Práctica 1 - Ejercicio 3: procesado de opciones con getopt().
 *
 * Uso: ./getopt [-h] [-e] [-l longitud] titulo
 *   -h  muestra la ayuda
 *   -e  imprime pares en vez de impares
 *   -l  número de elementos de la secuencia
 * El título es obligatorio y se obtiene con argv[optind].
""")
c("ficheros_p1/ejercicio3/defs.h", """
 * Práctica 1 - Ejercicio 3: tipos y opciones del programa getopt.
""")
c("ficheros_p1/ejercicio4/show-passwd.c", """
 * Práctica 1 - Ejercicio 4: lectura y parseo de /etc/passwd.
 *
 * Uso: ./show-passwd [-h] [-v] [-p] [-c] [-i fichero_entrada] [-o fichero_salida]
 *   -v  salida detallada (por defecto)
 *   -p  salida con campos separados por '|'
 *   -c  salida CSV
 *   -i  fichero de entrada alternativo a /etc/passwd
 *   -o  fichero de salida alternativo a stdout
 *
 * Usa fgets(), strsep(), sscanf() y strdup() para separar y copiar campos.
""")
c("ficheros_p1/ejercicio4/defs.h", """
 * Práctica 1 - Ejercicio 4: estructura de una entrada de /etc/passwd y
 * opciones de salida del programa show-passwd.
""")

# ---------------- P2 ----------------
c("ficheros_p2/ejercicio1/show_file.c", """
 * Práctica 2 - Ejercicio 1: lectura y escritura byte a byte.
 *
 * Uso: ./show_file <fichero>
 * Abre el fichero, lee un byte con fread() y lo escribe en stdout con
 * fwrite(). Sustituye la versión original basada en getc()/putc().
""")
c("ficheros_p2/ejercicio2/write_strings.c", """
 * Práctica 2 - Ejercicio 2: escritura de cadenas terminadas en '\\0'.
 *
 * Uso: ./write_strings <fichero> <cadena1> [cadena2 ...]
 * Escribe cada argumento incluyendo su carácter terminador. Si el fichero
 * existe, se reescribe.
""")
c("ficheros_p2/ejercicio2/read_strings.c", """
 * Práctica 2 - Ejercicio 2: lectura de cadenas terminadas en '\\0'.
 *
 * Uso: ./read_strings <fichero>
 * loadstr() localiza el final de la cadena, retrocede con fseek(), reserva
 * memoria y lee la cadena completa. main() la imprime y la libera.
""")
c("ficheros_p2/ejercicio3/SimpleRecord.h", """
 * Práctica 2 - Ejercicio 3: estructura común para los ficheros de texto y
 * binarios.
""")
c("ficheros_p2/ejercicio3/write_records_text.c", """
 * Práctica 2 - Ejercicio 3A.1: escritura de registros en texto.
 *
 * Uso: ./write_records_text <fichero_salida>
 * Genera tres SimpleRecord y los escribe con fprintf() en formato:
 *   id valor etiqueta
""")
c("ficheros_p2/ejercicio3/read_records_text.c", """
 * Práctica 2 - Ejercicio 3A.2: lectura de registros en texto.
 *
 * Uso: ./read_records_text <fichero_entrada>
 * Lee los registros con fscanf() y muestra cada campo por pantalla.
""")
c("ficheros_p2/ejercicio3/write_records_bin.c", """
 * Práctica 2 - Ejercicio 3B.1: escritura de registros en binario.
 *
 * Uso: ./write_records_bin <fichero_salida>
 * Escribe cada SimpleRecord con fwrite() usando sizeof(SimpleRecord).
""")
c("ficheros_p2/ejercicio3/read_records_bin.c", """
 * Práctica 2 - Ejercicio 3B.2: lectura de registros en binario.
 *
 * Uso: ./read_records_bin <fichero_entrada>
 * Lee cada SimpleRecord con fread() y muestra sus campos.
""")
c("ficheros_p2/ejercicio3/conversion.c", """
 * Práctica 2 - Ejercicio 3D: conversión entre texto y binario.
 *
 * Uso: ./conversion [-i t|b] [-o t|b] <fichero_entrada> <fichero_salida>
 *   -i t|b  formato de entrada (texto por defecto)
 *   -o t|b  formato de salida (texto por defecto)
 * Los nombres "-" permiten usar stdin/stdout.
""")
m("ficheros_p2/ejercicio1/Makefile", """
Práctica 2 - Ejercicio 1.
Compila show_file y permite limpiar los ficheros generados con "make clean".
""")
m("ficheros_p2/ejercicio2/Makefile", """
Práctica 2 - Ejercicio 2.
Compila write_strings y read_strings con una regla genérica.
""")

# ---------------- P3 ----------------
c("ficheros_p3/ejercicio1/copy.c", """
 * Práctica 3 - Ejercicio 1: copia de ficheros regulares.
 *
 * Uso: ./copy <fichero_origen> <fichero_destino>
 * Usa open/read/write/close y copia en bloques de 512 bytes. En la última
 * lectura se escriben solo los bytes realmente leídos.
""")
c("ficheros_p3/ejercicio2/copy2.c", """
 * Práctica 3 - Ejercicio 2: copia de enlaces simbólicos.
 *
 * Uso: ./copy2 <origen> <destino>
 * Con lstat() distingue fichero regular, enlace simbólico y otros tipos.
 * - Regular: copia el contenido.
 * - Enlace: crea otro enlace que apunta a la misma ruta.
 * - Otro tipo: muestra un error y termina.
""")
c("ficheros_p3/ejercicio3/mostrar.c", """
 * Práctica 3 - Ejercicio 3: desplazamiento dentro de un fichero.
 *
 * Uso: ./mostrar [-n N] [-e] <fichero>
 *   -n N  número de bytes
 *   -e    muestra los N últimos bytes (si no, salta los N primeros)
 * Usa lseek() para colocar el marcador antes de leer byte a byte.
""")
c("ficheros_p3/ejercicio4/espacio.c", """
 * Práctica 3 - Ejercicio 4: recorrido recursivo de directorios.
 *
 * Uso: ./espacio <fichero_o_directorio> [...]
 * Suma los bloques de 512 bytes que ocupa cada fichero. Si encuentra un
 * directorio, recorre su contenido con opendir()/readdir() y descarta
 * las entradas "." y "..".
""")
c("ficheros_p3/ejercicio6/apertura.c", """
 * Práctica 3 - Ejercicio 6: permisos y modos de apertura.
 *
 * Uso: ./apertura -f <fichero> [-r] [-w]
 *   -f  fichero obligatorio
 *   -r  abrir para lectura
 *   -w  abrir para escritura
 * Intenta una escritura y una lectura para comprobar qué operaciones
 * permite el modo de apertura elegido.
""")
m("ficheros_p3/ejercicio1/Makefile", """
Práctica 3 - Ejercicio 1.
Regla genérica: compila todos los .c del directorio y limpia con make clean.
""")
m("ficheros_p3/ejercicio2/Makefile", """
Práctica 3 - Ejercicio 2.
Regla genérica: compila todos los .c del directorio y limpia con make clean.
""")
m("ficheros_p3/ejercicio3/Makefile", """
Práctica 3 - Ejercicio 3.
Regla genérica: compila todos los .c del directorio y limpia con make clean.
""")
m("ficheros_p3/ejercicio4/Makefile", """
Práctica 3 - Ejercicio 4.
Regla genérica: compila todos los .c del directorio y limpia con make clean.
""")

# ---------------- P4 ----------------
c("ficheros_p4/ejercicio1/run_commands.c", """
 * Práctica 4 - Ejercicio 1: creación de procesos y ejecución de comandos.
 *
 * Uso: ./run_commands -x "<comando>" | -s <fichero> [-b]
 *   -x  lanza un comando y espera su terminación
 *   -s  ejecuta los comandos de un fichero, uno por línea
 *   -b  solo con -s: lanza todos sin esperar y espera al final
 *
 * parse_command() construye el argv que necesita execvp(); launch_command()
 * crea el hijo con fork() y ejecuta el comando.
""")
c("ficheros_p4/ejercicio2/hilos.c", """
 * Práctica 4 - Ejercicio 2: creación y paso de parámetros a hilos.
 *
 * Crea 10 hilos. Cada uno recibe un struct con su número y su prioridad
 * ('P' para pares, 'N' para impares). El hilo copia los datos, libera la
 * memoria del argumento e imprime su identificador.
 *
 * Compilar con -pthread (ya incluido en el Makefile).
""")
c("ficheros_p4/ejercicio3/signalsyfork.c", """
 * Práctica 4 - Ejercicio 3: manejo de señales.
 *
 * Uso: ./signalsyfork <comando> [argumentos...]
 * El hijo ejecuta el comando con execvp(). El padre programa una alarma de
 * 5 segundos; cuando llega SIGALRM, el manejador envía SIGKILL al hijo.
 * Después espera al hijo y muestra si terminó normalmente o por señal.
 * También ignora SIGINT.
""")
c("ficheros_p4/ejercicio4/inicial.c", """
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
""")
m("ficheros_p4/ejercicio1/Makefile", """
Práctica 4 - Ejercicio 1.
Compila run_commands con avisos (-Wall) y permite make clean.
""")
m("ficheros_p4/ejercicio2/Makefile", """
Práctica 4 - Ejercicio 2.
Compila los .c del directorio con soporte de pthreads.
""")
m("ficheros_p4/ejercicio3/Makefile", """
Práctica 4 - Ejercicio 3.
Compila los .c del directorio y permite make clean.
""")
m("ficheros_p4/ejercicio4/Makefile", """
Práctica 4 - Ejercicio 4.
Compila los .c del directorio y elimina output.txt en make clean.
""")

# ---------------- P5 ----------------
c("ficheros_p5/disco.c", """
 * Práctica 5: control de aforo de una discoteca.
 *
 * Uso: ./disco <fichero_clientes>
 * El fichero contiene M y, a continuación, un 1/0 por cliente indicando
 * si es VIP. Se crean M hilos; cada uno entra, baila y sale.
 *
 * Sincronización:
 *   - m protege todos los contadores.
 *   - clientes_dentro no puede superar CAPACITY.
 *   - vip_esperando da prioridad a los VIP.
 *   - turno y turno_vip respetan el orden de llegada dentro de cada grupo.
""")
m("ficheros_p5/Makefile", """
Práctica 5.
Compila disco con pthreads y sin optimizaciones (-O0) para facilitar
la depuración de la sincronización.
""")

# ---------------- P6 ----------------
c("ficheros_p6/cocinero.c", """
 * Práctica 6: el cocinero de la tribu de salvajes.
 *
 * Crea los recursos compartidos (memoria compartida y semáforos) y ejecuta
 * el bucle del cocinero. Captura SIGINT y SIGTERM para terminar y limpiar.
 *
 * Semáforos:
 *   empty -> vale 1 cuando el caldero está vacío y se puede reponer.
 *   full  -> cuenta las raciones disponibles.
 *   lock  -> protege el acceso a la variable *buffer.
""")
c("ficheros_p6/salvajes.c", """
 * Práctica 6: los salvajes de la tribu.
 *
 * Uso: ./salvaje  (después de arrancar ./cocinero)
 * Abre la memoria compartida y los semáforos creados por el cocinero.
 * Cada salvaje come NUMITER veces: espera una ración, la consume y come.
 * Si el caldero se queda vacío, avisa al cocinero con sem_post(empty).
""")
m("ficheros_p6/Makefile", """
Práctica 6.
Compila cocinero y salvaje con pthreads y enlaza con -lrt para shm_open.
""")

# ---------------- Evaluación continua ----------------
c("evContinua_CyS/ciclistas.c", """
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
""")
m("evContinua_CyS/Makefile", """
Evaluación continua.
Compila ciclistas con pthreads y sin optimizaciones (-O0).
""")

# Aplicar
for path, header in headers.items():
    if not path.exists():
        print("NO EXISTE:", path)
        continue
    data = path.read_text(encoding="utf-8")
    if data.startswith(header):
        print("YA:", path)
        continue
    path.write_text(header + data, encoding="utf-8", newline="")
    print("OK:", path)
