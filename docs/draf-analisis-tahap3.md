- Tahap 1 (ISO/Disk): Firmware/BIOS/UEFI -> GRUB/Isolinux -> Kernel Linux -> initramfs/Plymouth -> systemd -> LightDM -> XFCE.
- Tahap 2 (Buildroot QEMU ARM64): QEMU virt -> Kernel ARM64 (Image) -> rootfs.ext2 -> systemd -> blitzos-info.service & layanan web/file.
| Metrik | Tahap 1 (BlitzOS.iso) | Tahap 2 (Buildroot ARM64) |
| :--- | :--- | :--- |
| Ukuran ISO / Image | (isi) | Image 13M, rootfs.ext2 512M |
| RAM saat idle | (isi) | (isi) |
| Waktu boot | (isi) | (isi) |
| Jumlah paket | (isi) | (isi) |
| Port terbuka | (isi) | (isi) |
- Registrasi perangkat karakter (alloc_chrdev_region, cdev, class) untuk /dev/blitzlog.
- Operasi open, read, write, dan release memakai ring buffer 4096 byte terlindungi mutex serta menyertakan token kelompok.
- systemd + paket web/file (lighttpd/vsftpd/openssh) memberi manajemen layanan terstandar dengan jejak memori lebih besar dibanding BusyBox minimal.
- Ring buffer ber-mutex mencegah race condition, dengan trade-off menimpa entri terlama saat penuh.
- Tahap 1 cocok untuk desktop/instalasi interaktif; Tahap 2 cocok untuk appliance server ringan terotomasi.
- Catat status aktual blitzos-info.service (FAILED saat boot), token yang tampil (TOKEN_KELOMPOK_2), kendala disk/rootfs, dan deklarasi AI.
