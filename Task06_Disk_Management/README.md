# Task 6 – Disk Management (4 marks)

## Concepts
- Low-level formatting creates sectors/tracks and physical sector metadata (normally done by the drive manufacturer).
- Partitioning divides a disk into logical regions using a partition table such as GPT.
- Logical formatting creates a filesystem (for example ext4 or XFS) within a partition.
- The boot process begins with firmware (BIOS/UEFI), selects a boot device, loads boot code/boot manager, then loads the OS kernel and initramfs. A boot block/EFI System Partition contains boot-related code and files.
- Bad blocks are handled by drive firmware remapping to spare sectors and by the OS/filesystem avoiding blocks that cannot be used.
- Swap provides backing for anonymous memory pages and can support hibernation when configured; it is not a substitute for sufficient RAM for latency-sensitive services.

## Linux inspection commands (read-only)
```bash
lsblk -o NAME,SIZE,TYPE,FSTYPE,MOUNTPOINTS
sudo fdisk -l
swapon --show
free -h
```
`fdisk -l` is read-only in this form. Do not run partition creation, formatting, RAID creation or destructive commands for this assignment.

## RAID comparison for six 4 TB disks
Assuming all disks have equal size and RAID metadata overhead is ignored:
- RAID 0: usable 24 TB; no redundancy; fastest aggregate throughput, but any disk failure loses the array.
- RAID 1: with six-way mirroring, usable 4 TB; can survive up to five disk failures if at least one mirror copy remains. Some RAID 1 implementations use pairs rather than six-way mirror; state the layout.
- RAID 5: usable (6−1)×4 = 20 TB; distributed single parity; survives one disk failure.
- RAID 10: three mirrored pairs striped; usable 12 TB; can survive multiple failures if no mirror pair loses both disks.

For a hospital records server, RAID 10 is a strong performance/rebuild choice when capacity budget allows; RAID 6 is also attractive for larger arrays because it tolerates two disk failures. RAID is not backup: maintain independent, tested backups and off-site copies.

## Swap placement
A swap file is flexible and easy to resize/manage. A dedicated swap partition can be useful for predictable placement or hibernation configuration. A separate physical device can reduce contention only if it is genuinely independent and sufficiently fast. For a hospital server, configure swap based on peak memory and operational policy; monitor pressure and avoid relying on swap for real-time performance.

## Calculations
For a simple independent per-drive annual failure probability q, approximate:
- RAID 1 six-way mirror data-loss probability from all six drives failing in the interval: q^6 (under the highly simplified independence assumption).
- RAID 5 data loss requires at least two drive failures during the vulnerable interval. For exactly six drives and independent probability q: sum from k=2 to 6 of C(6,k) q^k (1-q)^(6-k).
This simple model ignores correlated failures, rebuild duration, latent sector errors and controller issues; clearly state the limitations. Substitute the failure probability supplied by your lecturer or a clearly identified assumption.

## Read speed experiment
If both SSD and HDD are available, use a non-critical test file and a read-only command such as:
```bash
dd if=/path/to/testfile of=/dev/null bs=4M status=progress
```
Run several trials and account for cache effects. Do not use a raw disk device as the input and do not write to a disk device. Record exact device types and results.
