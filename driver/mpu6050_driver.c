#include <linux/module.h>
#include <linux/i2c.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/of.h>

#define REG_ACCEL_XOUT_H 0x3B
#define REG_PWR_MGMT_1   0x6B
#define REG_WHO_AM_I     0x75
#define WHO_AM_I_VALUE   0x68

struct mpu_data {
	struct i2c_client *client;
	struct miscdevice misc;
	struct mutex lock;
};

static ssize_t mpu_read(struct file *f, char __user *buf,
			size_t len, loff_t *off)
{
	struct mpu_data *d = container_of(f->private_data,
					  struct mpu_data, misc);
	u8 raw[6];
	char out[64];
	int n, ret;

	if (*off > 0)
		return 0;

	mutex_lock(&d->lock);
	ret = i2c_smbus_read_i2c_block_data(d->client, REG_ACCEL_XOUT_H,
					    sizeof(raw), raw);
	mutex_unlock(&d->lock);
	if (ret != sizeof(raw))
		return ret < 0 ? ret : -EIO;

	n = scnprintf(out, sizeof(out), "%d %d %d\n",
		      (s16)((raw[0] << 8) | raw[1]),
		      (s16)((raw[2] << 8) | raw[3]),
		      (s16)((raw[4] << 8) | raw[5]));
	return simple_read_from_buffer(buf, len, off, out, n);
}

static const struct file_operations mpu_fops = {
	.owner = THIS_MODULE,
	.read  = mpu_read,
};

static int mpu_probe(struct i2c_client *client)
{
	struct mpu_data *d;
	int id, ret;

	id = i2c_smbus_read_byte_data(client, REG_WHO_AM_I);
	if (id < 0)
		return id;
	if (id != WHO_AM_I_VALUE) {
		dev_err(&client->dev, "WHO_AM_I inattendu: 0x%02x\n", id);
		return -ENODEV;
	}

	d = devm_kzalloc(&client->dev, sizeof(*d), GFP_KERNEL);
	if (!d)
		return -ENOMEM;
	d->client = client;
	mutex_init(&d->lock);

	ret = i2c_smbus_write_byte_data(client, REG_PWR_MGMT_1, 0x00);
	if (ret < 0)
		return ret;

	d->misc.minor = MISC_DYNAMIC_MINOR;
	d->misc.name  = "mpu6050";
	d->misc.fops  = &mpu_fops;
	d->misc.mode  = 0440;
	i2c_set_clientdata(client, d);

	return misc_register(&d->misc);
}

static void mpu_remove(struct i2c_client *client)
{
	struct mpu_data *d = i2c_get_clientdata(client);

	misc_deregister(&d->misc);
	i2c_smbus_write_byte_data(client, REG_PWR_MGMT_1, 0x40);
}

static const struct of_device_id mpu_of_match[] = {
	{ .compatible = "invensense,mpu6050" },
	{ }
};
MODULE_DEVICE_TABLE(of, mpu_of_match);

static const struct i2c_device_id mpu_id[] = {
	{ "mpu6050", 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, mpu_id);

static struct i2c_driver mpu_driver = {
	.driver = {
		.name = "mpu6050",
		.of_match_table = mpu_of_match,
	},
	.probe    = mpu_probe,
	.remove   = mpu_remove,
	.id_table = mpu_id,
};
module_i2c_driver(mpu_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Driver I2C MPU6050");
