#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "virt_cooler"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("random beaver");
MODULE_DESCRIPTION("Virtual Character Device Driver 18 Pro Max Ultra Chicken McNugget 23MP And Knuckles");

static int major_number;
static int read_count = 0;

static int dev_open(struct inode *inodep, struct file *filep) {
	printk(KERN_INFO "virtual_cooler_18promax: device opened by user process.\n");
	return 0;
}

static ssize_t dev_read(struct file *filep, char *buffer, size_t len, loff_t *offset) {
	char message[64];
	int msg_len;
	int errors;

	//if (*offset > 0)
	//	return 0;

	read_count++;

	msg_len = snprintf(message, sizeof(message), "wow you just read some data from this device!\n");

	errors = copy_to_user(buffer, message, msg_len);
	if (errors != 0) {
		printk(KERN_ALERT "virtual_cooler_18promax: error while copying some bytes to ring 3.\n");
		return -EFAULT;
	}

	*offset += msg_len;
	printk(KERN_INFO "virtual_cooler_18promax: sent %d bytes to user.\n", msg_len);
	return msg_len;
}

static int dev_release(struct inode *inodep, struct file *filep) {
	printk(KERN_INFO "virtual_cooler_18promax: device closed\n");
	return 0;
}

static struct file_operations fops = {
	.open = dev_open,
	.read = dev_read,
	.release = dev_release,
	.owner = THIS_MODULE
};

static int __init cooler_init(void) {
	major_number = register_chrdev(0, DEVICE_NAME, &fops);
	if (major_number < 0) {
		printk(KERN_ALERT "virtual_cooler_18promax: cannot register chardev.\n");
		return major_number;
	}

	printk(KERN_INFO "virtual_cooler_18promax: module is loaded to ring 0. allocated major number: %d.\n", major_number);
	return 0;
}

static void __exit cooler_exit(void) {
	unregister_chrdev(major_number, DEVICE_NAME);
	printk(KERN_INFO "virtual_cooler_18promax: module unloaded from kernel.\n");
}

module_init(cooler_init);
module_exit(cooler_exit);
