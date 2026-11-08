obj-m += mpu6050_driver.o
BR := $(HOME)/projet/buildroot-2025.02.14/output
KDIR := $(shell ls -d $(BR)/build/linux-* | grep -v headers | head -1)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm64 CROSS_COMPILE=$(BR)/host/bin/aarch64-linux- modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
