#! /bin/sh
start_swap() {
modprobe ramzswap num_devices=1 disksize_kb=16384
temp=`grep ramzswap /proc/devices`
b_major=${temp%%ramzswap}
mknod /dev/ramzswap0 b $b_major 0
/sbin/rzscontrol /dev/ramzswap0 disksize_kb=16384 --init
swapon /dev/ramzswap0
}
start_swap & 
