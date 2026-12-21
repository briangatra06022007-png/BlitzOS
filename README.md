# BlitzOS
berbeda beda tetap satu jua
## Tahap 2 — Buildroot ARM64 (Kelompok 4)
**Use case:** Server web/file ringan (`nginx` / `lighttpd` + transfer file)
**Arsitektur:** QEMU ARM64 (`aarch64`) | **Init:** `systemd`
**Modifikasi Kernel (B3):** Character device driver `/dev/blitzlog` (ring buffer log)
**Jalankan QEMU:** `./run.sh`
