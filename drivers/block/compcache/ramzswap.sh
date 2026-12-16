#! /bin/sh
start_swap() {
modprobe ramzswap num_devices=1 disksize_kb=8192 memlimit_kb=2048
temp=`grep ramzswap /proc/devices`
b_major=${temp%%ramzswap}
mknod /dev/ramzswap0 b $b_major 0
swapon /dev/ramzswap0
}
start_swap & 
