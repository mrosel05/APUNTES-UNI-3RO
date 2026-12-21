/*
 * buffermod.c - Buffer de 512 bytes accesible como dispositivo de caracteres.
 *
 * Compilación:
 *   make
 *
 * Carga:
 *   sudo insmod buffermod.ko
 *
 * Crear el fichero de dispositivo:
 *   sudo dmesg | tail
 *   sudo mknod -m 666 /dev/buffermod c <major> 0
 *
 * Prueba:
 *   cat /dev/buffermod                  // vacío
 *   echo cool_string > /dev/buffermod
 *   cat /dev/buffermod                  // cool_string
 *   cat /dev/buffermod                  // cool_string
 *   echo cooler string > /dev/buffermod
 *   cat /dev/buffermod                  // cooler string
 *
 * Limpieza:
 *   sudo rm /dev/buffermod
 *   sudo rmmod buffermod
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/uaccess.h>	/* for copy_to_user */
#include <linux/cdev.h>
#include <linux/string.h>

/*
 * Prototipos de las operaciones del dispositivo. buffermod solo necesita
 * read y write; no implementa open ni release.
 */
static ssize_t device_read(struct file *, char *, size_t, loff_t *);
static ssize_t device_write(struct file *, const char *, size_t, loff_t *);

#define SUCCESS 0
#define DEVICE_NAME "buffermod"	/* Dev name as it appears in /proc/devices   */
#define MAX_BYTES 512

/*
 * Variables globales del módulo (static: visibles solo en este fichero).
 * msg contiene el último texto escrito por el usuario y está terminado
 * siempre en '\0'. MAX_BYTES incluye ese terminador.
 */

static dev_t start;
static struct cdev* chardev=NULL;
static char msg[MAX_BYTES];	/* The msg the device will give when asked */

static struct file_operations fops = {
    .read = device_read,
    .write = device_write,
	/* Poniendo el campo owner a THIS_MODULE se hará un try_module_get antes de
	 * invocar a open y un module_put tras invocar el close, actualizando así de
	 * forma segura el contador de usuarios del módulo
	 */
	.owner = THIS_MODULE
};

/*
 * Se ejecuta al cargar el módulo (insmod).
 *   1. Reserva un rango de números major/minor.
 *   2. Crea y registra la estructura cdev con sus operaciones.
 *   3. Imprime en el log el comando mknod que debe ejecutar el usuario.
 */
static int buffermod_init(void)
{
    int major;		/* Major number assigned to our device driver */
    int minor;		/* Minor number assigned to the associated character device */
    int ret;
    msg[0] = '\0';

    /* Get available (major,minor) range */
    if ((ret=alloc_chrdev_region (&start, 0, 1,DEVICE_NAME))) {
        printk(KERN_INFO "Can't allocate chrdev_region()");
        return ret;
    }

    /* Create associated cdev */
    if ((chardev=cdev_alloc())==NULL) {
        printk(KERN_INFO "cdev_alloc() failed ");
        unregister_chrdev_region(start, 1);
        return -ENOMEM;
    }

    cdev_init(chardev,&fops);

    if ((ret=cdev_add(chardev,start,1))) {
        printk(KERN_INFO "cdev_add() failed ");
        kobject_put(&chardev->kobj);
        unregister_chrdev_region(start, 1);
        return ret;
    }

    major=MAJOR(start);
    minor=MINOR(start);

    printk(KERN_INFO "I was assigned major number %d. To talk to\n", major);
    printk(KERN_INFO "the driver, create a dev file with\n");
    printk(KERN_INFO "'sudo mknod -m 666 /dev/%s c %d %d'.\n", DEVICE_NAME, major,minor);
    printk(KERN_INFO "Try to cat and echo to the device file.\n");
    printk(KERN_INFO "Remove the device file and module when done.\n");

    return SUCCESS;
}

/*
 * Se ejecuta al descargar el módulo (rmmod). El orden de limpieza es el
 * inverso al de creación: primero el cdev y después el rango major/minor.
 */
static void buffermod_exit(void)
{
    /* Destroy chardev */
    if (chardev)
        cdev_del(chardev);

    /*
     * Unregister the device
     */
    unregister_chrdev_region(start, 1);
}

/*
 * read(): copia al espacio de usuario el contenido de msg.
 *
 * *offset es la posición del fichero:
 *   - vale 0 en el primer read() tras abrir /dev/buffermod
 *   - avanza con cada lectura
 * Cuando ya se ha entregado todo el buffer devolvemos 0 para que cat
 * termine (EOF). Como cada open() reinicia *offset a 0, dos cat seguidos
 * devuelven el mismo contenido.
 */
static ssize_t device_read(struct file *filp,	/* see include/linux/fs.h   */
                           char *buffer,	/* buffer to fill with data */
                           size_t length,	/* length of the buffer     */
                           loff_t * offset)
{
    
    int msg_len, bytes_to_read;

    /* Bytes que quedan por entregar desde la posición actual. */
    msg_len = strlen(msg) - *offset;

    /* Si ya hemos entregado todo el mensaje, EOF. */
    if(msg_len <= 0)
        return 0;

    bytes_to_read = (length < msg_len) ? length : msg_len;

    if (copy_to_user(buffer, &msg[*offset], bytes_to_read))
        return -EFAULT;

    *offset += bytes_to_read;
    return bytes_to_read;
}

/*
 * write(): reemplaza el contenido del buffer con los len bytes escritos.
 *
 * - len NO incluye el '\0': buff viene de write(2), no es una cadena C.
 * - Necesitamos len + 1 bytes: len caracteres + terminador.
 * - copy_from_user() es obligatorio porque buff es memoria de usuario.
 * - Si no cabe en msg[] devolvemos -EFBIG.
 * - Si la copia falla devolvemos -EFAULT.
 */
static ssize_t
device_write(struct file *filp, const char *buff, size_t len, loff_t * off)
{
    /*
     * len debe ser menor que MAX_BYTES para que quepa también el '\0'.
     * Si el usuario intenta escribir 512 bytes o más, devolvemos -EFBIG.
     */
    if (len >= MAX_BYTES)
        return -EFBIG;

    /* Copia segura desde el espacio de usuario al buffer del módulo. */
    if (copy_from_user(msg, buff, len))
        return -EFAULT;

    /* write(2) no incluye el terminador: lo añadimos nosotros. */
    msg[len] = '\0';
    return len;
}

/*
 * module_init/module_exit registran las funciones que el kernel ejecutará
 * al cargar (insmod) y descargar (rmmod) el módulo.
 */
module_init(buffermod_init);
module_exit(buffermod_exit);

MODULE_LICENSE("GPL");
