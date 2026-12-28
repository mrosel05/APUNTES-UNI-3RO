/*
 * hello.c - El módulo del kernel más simple.
 *
 * Compilación:
 *   make
 *
 * Carga del módulo:
 *   sudo insmod hello.ko
 *
 * Verificación:
 *   lsmod | grep hello
 *   sudo dmesg | tail      // debe aparecer "Hello world."
 *
 * Descarga:
 *   sudo rmmod hello       // rmmod recibe el nombre, no el .ko
 */
#include <linux/module.h>   // Needed by all modules
#include <linux/kernel.h>   // Needed for KERN_ALERT
#include <linux/init.h>     // Needed for the macros

static int hello_init(void)
{
    printk(KERN_INFO "Hello world.\n");

    /*
     * Un valor distinto de 0 indicaría que la carga del módulo ha fallado.
     */
    return 0;
}

static void hello_exit(void)
{
    printk(KERN_INFO "Goodbye world.\n");
}

/*
 * module_init/module_exit registran las funciones que el kernel ejecutará
 * al cargar (insmod) y descargar (rmmod) el módulo.
 */
module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
