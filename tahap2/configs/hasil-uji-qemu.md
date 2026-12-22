# Hasil Uji QEMU ARM64 & Metrik Tahap 3 (BlitzOS — Kelompok 2)
- Mesin uji: empat@ubuntumodif (non-root)
- Banner boot: BlitzOS (Buildroot ARM64 + systemd)
- Token yang tampil saat boot: TOKEN_KELOMPOK_2 (target tim: BLITZOS-K2-2026)
- Ukuran Image: 13M
- Ukuran rootfs.ext2: 512M
- Layanan aktif: Lighttpd Daemon, OpenSSH server daemon, vsftpd FTP server, D-Bus
- Status blitzos-info.service: FAILED saat boot (cek systemctl status & journalctl)
- Status /dev/blitzlog & test_blitzlog: isi dari hasil pengujian shell QEMU di atas
