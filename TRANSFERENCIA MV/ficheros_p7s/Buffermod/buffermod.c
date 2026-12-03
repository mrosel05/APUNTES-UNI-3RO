/*
 *  chardev.c: Creates a read-only char device that says how many times
 *  you've read from the dev file
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/uaccess.h>	/* for copy_to_user */
#include <linux/cdev.h>

/*
 *  Prototypes
 */
static ssize_t device_read(struct file *, char *, size_t, loff_t *);
static ssize_t device_write(struct file *, const char *, size_t, loff_t *);

#define SUCCESS 0
#define DEVICE_NAME "buffermod"	/* Dev name as it appears in /proc/devices   */
#define MAX_BYTES 512

/*
 * Global variables are declared as static, so are global within the file.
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
 * This function is called when the module is loaded
 */
static int chardev_init(void)
{
    msg[0] = '\0';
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
 * This function is called when the module is unloaded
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
 * Called when a process, which already opened the dev file, attempts to
 * read from it.
 */
static ssize_t device_read(struct file *filp,	/* see include/linux/fs.h   */
                           char *buffer,	/* buffer to fill with data */
                           size_t length,	/* length of the buffer     */
                           loff_t * offset)
{
    
    int msg_len, bytes_to_read;
    msg_len = strlen(msg) - *offset;

    if(msg_len <= 0)
        return 0;

    bytes_to_read = (length < msg_len) ? length : msg_len;

    if (copy_to_user(buffer, &msg[*offset], bytes_to_read))
        return -EFAULT;

    *offset += bytes_to_read;
    return bytes_to_read;
}

/*
 * Called when a process writes to dev file: echo "hi" > /dev/chardev
 */
static ssize_t
device_write(struct file *filp, const char *buff, size_t len, loff_t * off)
{
    if (len >= MAX_BYTES)
        return -EFBIG;

    if (copy_from_user(msg, buff, len))
        return -EFAULT;

    msg[len] = '\0';
    return len;
}

module_init(chardev_init);
module_exit(chardev_exit);

MODULE_LICENSE("GPL");
