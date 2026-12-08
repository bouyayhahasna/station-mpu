#!/bin/sh
# Usage: ./deploy.sh <pi-ip>
set -e
PI=${1:?usage: ./deploy.sh <pi-ip>}
BR=$HOME/projet/buildroot-2025.02.14/output
(cd driver && make)
$BR/host/bin/aarch64-linux-gcc -Wall app/monitor.c -o app/monitor -lm
scp driver/mpu6050_driver.ko app/monitor root@$PI:/root/
echo "Deployed to $PI"
