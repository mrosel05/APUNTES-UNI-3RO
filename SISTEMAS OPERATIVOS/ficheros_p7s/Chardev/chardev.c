/*
 * chardev.c - Dispositivo de caracteres de solo lectura.
 *
 * Cada open() prepara un mensaje con el número de veces que se ha abierto
 * el dispositivo; cada read() va entregando ese mensaje y write() devuelve
 * -EPERM.
 *
 * Compilación:
 *   make
 *
 * Carga:
 *   sudo insmod chardev.ko
 *
 * Crear el fichero de dispositivo:
 *   sudo dmesg | tail
 *   // el log indica: "I was assigned major number N..."
 *   sudo mknod -m 666 /dev/chardev c <major> 0
 *
 * Prueba:
 *   cat /dev/chardev          // "I already told you 0 times Hello world!"
 *   cat /dev/chardev          // "I already told you 1 times Hello world!"
 *   echo hola > /dev/chardev  // falla: write devuelve -EPERM
 *
 * Limpieza:
 *   sudo rm /dev/chardev
 *   sudo rmmod chardev
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/uaccess.h>	/* for copy_to_user */
#include <linux/cdev.h>

/*
 * Prototipos de las operaciones del dispositivo. Coinciden con los campos
 * de struct file_operations que se rellenan más abajo.
 */
static int device_open(struct inode *, struct file *);
static int device_release(struct inode *, struct file *);
static ssize_t device_read(struct file *, char *, size_t, loff_t *);
static ssize_t device_write(struct file *, const char *, size_t, loff_t *);

#define SUCCESS 0
#define DEVICE_NAME "chardev"	/* Dev name as it appears in /proc/devices   */
#define BUF_LEN 80		/* Max length of the message from the device */

/*
 * Variables globales del módulo (static: visibles solo en este fichero).
 * start guarda el par (major, minor) asignado por el kernel.
 */

static dev_t start;
static struct cdev* chardev=NULL;
static int Device_Open = 0;	/* Is device open?
				 * Used to prevent multiple access to device */
static char msg[BUF_LEN];	/* The msg the device will give when asked */
static char *msg_Ptr;		/* This will be initialized every time the
				   device is opened successfully */
static int counter=0;		/* Tracks the number of times the character
				 * device has been opened */

static struct file_operations fops = {
    .read = device_read,
    .write = device_write,
    .open = device_open,
    .release = device_release,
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
static int chardev_init(void)
{
    int major;		/* Major number assigned to our device driver */
    int minor;		/* Minor number assigned to the associated character device */
    int ret;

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
static void chardev_exit(void)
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
 * open(): se ejecuta cada vez que un proceso abre /dev/chardev.
 * - Device_Open evita que dos procesos usen el dispositivo a la vez.
 * - Cada apertura genera un mensaje nuevo e incrementa el contador.
 * - msg_Ptr se reinicia para que la primera lectura empiece por el principio.
 */
static int device_open(struct inode *inode, struct file *file)
{
    if (Device_Open)
        return -EBUSY;

    Device_Open++;

    /* Initialize msg */
    sprintf(msg, "I already told you %d times Hello world!\n", counter++);

    /* Initially, this points to the beginning of the message */
    msg_Ptr = msg;

    return SUCCESS;
}

/*
 * release(): se ejecuta al cerrar el dispositivo (close).
 * Libera la marca Device_Open para permitir la siguiente apertura.
 */
static int device_release(struct inode *inode, struct file *file)
{
    Device_Open--;		/* We're now ready for our next caller */

    return 0;
}

/*
 * read(): entrega al espacio de usuario los bytes del mensaje.
 * msg_Ptr avanza tras cada lectura; cuando llega al '\0' devolvemos 0,
 * que es la marca de fin de fichero que espera cat.
 */
static ssize_t device_read(struct file *filp,	/* see include/linux/fs.h   */
                           char *buffer,	/* buffer to fill with data */
                           size_t length,	/* length of the buffer     */
                           loff_t * offset)
{
    /*
     * Número máximo de bytes que el usuario ha pedido en esta lectura.
     */
    int bytes_to_read = length;

    /*
     * Si ya hemos llegado al '\0', devolvemos 0 (fin de fichero).
     * Sin esto, cat no terminaría nunca.
     */
    if (*msg_Ptr == 0)
        return 0;

    /* No leer más allá del final del mensaje. */
    if (bytes_to_read > strlen(msg_Ptr))
        bytes_to_read=strlen(msg_Ptr);

    /*
     * Copiamos al buffer de usuario con copy_to_user(), nunca con memcpy:
     * buffer es una dirección del espacio de usuario y puede no ser válida.
     */
    if (copy_to_user(buffer,msg_Ptr,bytes_to_read))
        return -EFAULT;

    /* Avanzamos el puntero para la siguiente lectura. */
    msg_Ptr+=bytes_to_read;

    /*
     * read() devuelve el número real de bytes copiados. cat volverá a
     * llamar a read() hasta que devolvamos 0.
     */
    return bytes_to_read;
}

/*
 * write(): este dispositivo es de solo lectura. Devolvemos -EPERM y el
 * kernel hace que la escritura del usuario falle con "Operación no permitida".
 */
static ssize_t
device_write(struct file *filp, const char *buff, size_t len, loff_t * off)
{
    printk(KERN_ALERT "Sorry, this operation isn't supported.\n");
    return -EPERM;
}

/*
 * module_init/module_exit registran las funciones que el kernel ejecutará
 * al cargar (insmod) y descargar (rmmod) el módulo.
 */
module_init(chardev_init);
module_exit(chardev_exit);

MODULE_LICENSE("GPL");
