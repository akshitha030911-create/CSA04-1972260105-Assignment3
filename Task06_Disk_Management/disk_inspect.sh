#!/bin/sh
set -eu
echo "=== Block devices and mounted filesystems ==="
lsblk -o NAME,SIZE,TYPE,FSTYPE,MOUNTPOINTS
echo
echo "=== Swap ==="
swapon --show
echo
echo "=== Memory ==="
free -h
echo
echo "=== Kernel ==="
uname -a
echo
echo "If you need partition-table detail, run: sudo fdisk -l"
echo "This script intentionally performs inspection only; it does not modify disks."
