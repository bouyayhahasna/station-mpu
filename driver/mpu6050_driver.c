#include <linux/module.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

static ssize_t mpu_read(struct file *f, char __user *buf,
                        size_t len, loff_t *off)
{
    const char msg[] = "mpu6050: pas encore de capteur\n";

    return simple_read_from_buffer(buf, len, off, msg, sizeof(msg) - 1);
}

static const struct file_operations mpu_fops = {
    .owner = THIS_MODULE,
    .read  = mpu_read,
};

static struct miscdevice mpu_dev = {
    .minor = MISC_DYNAMIC_MINOR,
    .name  = "mpu6050",
    .fops  = &mpu_fops,
    .mode  = 0440,
};

module_misc_device(mpu_dev);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Squelette driver MPU6050");
