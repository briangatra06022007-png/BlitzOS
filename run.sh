#!/usr/bin/env bash
set -e
IMG_DIR="${1:-$HOME/proyek-buildroot/buildroot/output/images}"
qemu-system-aarch64 \
  -M virt \
  -cpu cortex-a57 \
  -m 1024 \
  -nographic \
  -kernel "$IMG_DIR/Image" \
  -append "root=/dev/vda console=ttyAMA0" \
  -drive file="$IMG_DIR/rootfs.ext2",if=none,format=raw,id=hd0 \
  -device virtio-blk-device,drive=hd0 \
  -netdev user,id=net0,hostfwd=tcp::8080-:80 \
  -device virtio-net-device,netdev=net0
