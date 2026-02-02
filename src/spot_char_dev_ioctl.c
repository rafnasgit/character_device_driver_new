#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include "../include/spot_char_dev_ioctl.h"


/* The maximum length of the message for the device */
#define BUFFER_LENGTH	64

/* The name for our device, as it will appear in /proc/devices */
#define DEVICE_NAME		"spot_char_dev"

/* The message the device will give when asked */
char device_buf[BUFFER_LENGTH] = "Hello from SPOT char device buffer!\n";

int number = 1234;

static int major;

static ssize_t spot_char_dev_read(struct file *file, char *user_buffer,
			size_t len, loff_t *offset)
{

	if(*offset >= BUFFER_LENGTH){
		pr_info("spot_char_driver - nothing to read!\n");
		return 0;
	}

	int to_copy = (len + *offset) < BUFFER_LENGTH ? len : BUFFER_LENGTH - *offset;
	int not_copied, delta;

	pr_info("spot_char_driver - asked to read %ld bytes from offset %lld, but can only read %d bytes\n",
			len, *offset, to_copy);

	not_copied = copy_to_user(user_buffer, &device_buf[*offset], to_copy);
	delta = to_copy - not_copied;

	*offset += delta;

	pr_info("spot_char_driver - read %d bytes, new offset: %lld\n", delta, *offset);

	return delta;
}

static ssize_t spot_char_dev_write(struct file *file, const char *user_buffer,
			size_t len, loff_t *offset)
{

	if(*offset >= BUFFER_LENGTH){
		pr_warn("spot_char_driver - reached end of buffer, cannot write!\n");
		return 0;
	}

	int to_copy = (len + *offset) < BUFFER_LENGTH ? len : BUFFER_LENGTH - *offset;
	int not_copied, delta;

	pr_info("spot_char_driver - asked to write %ld bytes from offset %lld, but can only write %d bytes\n",
			len, *offset, to_copy);

	not_copied = copy_from_user(&device_buf[*offset], user_buffer, to_copy);
	delta = to_copy - not_copied;

	*offset += delta;
	device_buf[*offset] = '\0';

	pr_info("spot_char_driver - wrote %d bytes, new offset: %lld\n", delta, *offset);

	return delta;
}


static int spot_char_dev_open(struct inode *inode, struct file *filep)
{

	pr_info("spot_char_driver - device opened (major: %d, minor: %d)\n",
				imajor(inode), iminor(inode));
	pr_info("spot_char_driver - device opened (mode: 0x%x, flags: 0x%x)\n",
					filep->f_mode, filep->f_flags);
	return 0;
}

static int spot_char_dev_release(struct inode *inode, struct file *filep)
{

	pr_info("spot_char_driver - device closed (major: %d, minor: %d)\n",
					imajor(inode), iminor(inode));
	return 0;
}


static long int spot_char_dev_ioctl(struct file *filep, unsigned cmd, unsigned long int arg)
{

	int ret = 0;
	struct spot_char_device devinfo;
	switch(cmd){

		case WR_VALUE:
			if(copy_from_user(&number, (int *)arg, sizeof(number))){
				pr_warn("spot_char_driver - ioctl failed to write \n");
			}else{
				pr_info("spot_char_driver - new value is stored in number (%d)\n", number);
			}
			//copy_from_user(&device_buf, arg, BUFFER_LENGTH);
			break;

		case RD_VALUE:
			if(copy_to_user((int *)arg, &number, sizeof(number))){
				//copy_to_user(arg, &device_buf, BUFFER_LENGTH);
				pr_warn("spot_char_driver - ioctl failed to read!\n");
			}
			break;
		case SETDEVINFO:
			if(copy_from_user(&devinfo, (struct spot_char_device *)arg, sizeof(devinfo))){				
				pr_warn("spot_char_driver - ioctl failed to set devinfo\n");
			}else{
				pr_info("spot_char_driver - ioctl set device info: serial=%d, name=%s\n",
						devinfo.serial, devinfo.devicename);
			}
			break;

		default:
			pr_warn("spot_char_driver - invlaid ioctl provided\n");
			ret = -1;
			break;		
	}
	return ret;

}

static const struct file_operations file_ops = {

	.open = spot_char_dev_open,
	.release = spot_char_dev_release,
	.read = spot_char_dev_read,
	.write = spot_char_dev_write,
	.unlocked_ioctl = spot_char_dev_ioctl
};

static int __init spot_char_dev_init(void)
{

	major = register_chrdev(0, DEVICE_NAME, &file_ops);
	if (major < 0) {
		pr_emerg("spot_char_driver - unable to register device!\n");
		return major;
	}
	pr_info("spot_char_driver - succeffully registered device (major: %d)!\n", major);

	return 0;
}
static void __exit spot_char_dev_exit(void)
{
	pr_warn("spot_char_driver - driver will be unregistered!\n");
	unregister_chrdev(major, DEVICE_NAME);
	pr_alert("spot_char_driver - unregistered driver. Tschuss!\n");
}

module_init(spot_char_dev_init);
module_exit(spot_char_dev_exit);



/* Module Information */
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rafnas AK / rafnasgit");
MODULE_DESCRIPTION("Module exposes a character device with ioctl");
MODULE_VERSION("v0.1");

