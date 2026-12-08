# Embedded Linux Monitoring Station (Raspberry Pi 4)

Custom embedded Linux built with Buildroot, an I2C kernel driver for the
MPU6050 sensor, and a user-space application for anomaly detection
(predictive maintenance from vibrations).

## Contents
- `buildroot/station_defconfig`: Buildroot configuration (Pi 4, 64-bit, SSH with dropbear)
- `driver/mpu6050_driver.c`: kernel driver, exposes `/dev/mpu6050` (read-only, mode 0440)
- `driver/mpu6050-overlay.dts`: Device Tree overlay (bus i2c1, address 0x68)
- `app/monitor.c`: rolling mean and standard deviation, alert at 3 standard deviations

## Build
- Image: load `buildroot/station_defconfig` in Buildroot 2025.02.14 (Bootlin aarch64 toolchain), then `make`
- Driver: `cd driver && make`
- Application: `aarch64-linux-gcc app/monitor.c -o monitor -lm`

## Status
- Done: Linux image built and flashed, cross-compilation validated, driver and overlay compiled, application written
- Next: test on the Raspberry Pi with the MPU6050, validate against an Arduino reference, security hardening, remote debugging (gdbserver), measurements
